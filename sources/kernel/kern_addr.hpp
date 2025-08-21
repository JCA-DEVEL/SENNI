/**
 * Project:  Senni
 * File:     kern_addr.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "kern_constants.hpp"
#include <ng/assert.hpp>
#include <ng/math.hpp>
#include <ng/optional.hpp>
#include <ng/span.hpp>
#include <ng/traits.hpp>
#include <ng/types.hpp>

namespace ng { namespace kern {

    namespace detail {
        enum class AddrTag : u8 { Physical, Virtual };

        extern uptr s_hhdmOffset;
    } // namespace detail

    /**
     * @brief Set the offset for higher half direct mapping
     *
     * @param offset
     */
    inline void SetHhdmOffset(uptr offset) { detail::s_hhdmOffset = offset; }

    /**
     * @brief Get the offset for higher half direct mapping
     *
     * @return uptr
     */
    inline uptr GetHhdmOffset() {
        NG_DEBUG_ASSERT_NONZERO(detail::s_hhdmOffset);
        return detail::s_hhdmOffset;
    }

    /**
     * @brief Tagged address
     *
     * @tparam AddrTag address tag
     */
    template <detail::AddrTag AddrTag>
    class Addr {
      public:
        /**
         * @brief Create an uninitialized tagged address
         *
         */
        constexpr Addr() {}
        /**
         * @brief Create a tagged address with null value
         *
         */
        constexpr Addr(decltype(nullptr)) : m_value(0) {}
        /**
         * @brief Create a tagged address from integer
         *
         */
        constexpr Addr(uptr value) : m_value(value) {}

        /**
         * @brief Construct virtual-tagged address from pointer
         *
         * @tparam T
         */
        template <typename T>
        constexpr Addr(T *value) : m_value(reinterpret_cast<uptr>(value)) {
            static_assert(AddrTag == detail::AddrTag::Virtual, "Only virtual addresses can be created from pointers");
        }

        /**
         * @brief Returns the address as pointer to T
         *
         * @tparam T Type
         * @return constexpr T* Pointer
         */
        template <typename T>
        constexpr T *AsPtr() const {
            return reinterpret_cast<T *>(AsVirtual().AsUptr());
        }

        /**
         * @brief Returns the address as pointer to void
         *
         * @return constexpr void* Pointer
         */
        constexpr void *AsVoidPtr() const { return AsVirtual().template AsPtr<void>(); }

        /**
         * @brief Implicit conversion to pointer of type T
         *
         * @tparam T Type
         * @return T * Pointer
         */
        template <typename T>
        operator T *() const {
            return AsVirtual().template AsPtr<T>();
        }

        /**
         * @brief Returns the tagged address as integer value
         *
         * @return constexpr uptr Address
         */
        constexpr uptr AsUptr() const { return m_value; }

        constexpr bool operator==(const Addr &other) const { return m_value == other.m_value; }
        constexpr bool operator==(decltype(nullptr)) const { return m_value == 0; }
        constexpr bool operator!=(const Addr &other) const { return m_value != other.m_value; }
        constexpr bool operator<(const Addr &other) const { return m_value < other.m_value; }
        constexpr bool operator<=(const Addr &other) const { return m_value <= other.m_value; }
        constexpr bool operator>(const Addr &other) const { return m_value > other.m_value; }
        constexpr bool operator>=(const Addr &other) const { return m_value >= other.m_value; }

        constexpr Addr operator+(uptr offset) const { return Addr(m_value + offset); }
        constexpr Addr operator-(uptr offset) const { return Addr(m_value - offset); }
        constexpr Addr operator/(uptr divisor) const { return m_value / divisor; }
        constexpr Addr operator%(uptr divisor) const { return m_value % divisor; }
        constexpr Addr operator&(uptr mask) const { return m_value & mask; }
        constexpr Addr operator|(uptr mask) const { return m_value | mask; }
        constexpr Addr operator^(uptr mask) const { return m_value ^ mask; }
        constexpr Addr operator<<(uptr shift) const { return m_value << shift; }
        constexpr Addr operator>>(uptr shift) const { return m_value >> shift; }

        constexpr sptr operator-(const Addr &other) const { return static_cast<sptr>(m_value - other.m_value); }
        constexpr Addr operator+(const Addr &other) const { return m_value + other.m_value; }
        constexpr Addr operator/(const Addr &other) const { return m_value / other.m_value; }
        constexpr Addr operator%(const Addr &other) const { return m_value % other.m_value; }
        constexpr Addr operator&(const Addr &other) const { return m_value & other.m_value; }
        constexpr Addr operator|(const Addr &other) const { return m_value | other.m_value; }
        constexpr Addr operator^(const Addr &other) const { return m_value ^ other.m_value; }
        constexpr Addr operator<<(const Addr &other) const { return m_value << other.m_value; }
        constexpr Addr operator>>(const Addr &other) const { return m_value >> other.m_value; }

        constexpr Addr operator~() const { return ~m_value; }

        constexpr Addr &operator+=(uptr offset) {
            m_value += offset;
            return *this;
        }
        constexpr Addr &operator-=(uptr offset) {
            m_value -= offset;
            return *this;
        }
        constexpr Addr &operator++() {
            ++m_value;
            return *this;
        }
        constexpr Addr  operator++(int) { return Addr(m_value++); }
        constexpr Addr &operator--() {
            --m_value;
            return *this;
        }
        constexpr Addr operator--(int) { return Addr(m_value--); }

        constexpr explicit operator bool() const { return m_value != 0; }
        constexpr explicit operator uptr() const { return m_value; }

        /**
         * @brief Converts the address to a virtual address
         *
         * @return Addr<detail::AddrTag::Virtual>
         */
        Addr<detail::AddrTag::Virtual> AsVirtual() const {
            if constexpr (AddrTag == detail::AddrTag::Virtual) {
                return *this;
            } else if constexpr (AddrTag == detail::AddrTag::Physical) {
                return Addr<detail::AddrTag::Virtual>(m_value + GetHhdmOffset());
            } else {
                static_assert(false, "not supported AddrTag for AsVirtual");
            }
        }

        /**
         * @brief Converts the address to a physical address
         *
         * @return Addr<detail::AddrTag::Physical>
         */
        Addr<detail::AddrTag::Physical> AsPhysical() const {
            if constexpr (AddrTag == detail::AddrTag::Physical) {
                return *this;
            } else if constexpr (AddrTag == detail::AddrTag::Virtual) {
                return Addr<detail::AddrTag::Physical>(m_value - GetHhdmOffset());
            } else {
                static_assert(false, "not supported AddrTag for AsPhysical");
            }
        }

      private:
        uptr m_value;
    };

    /**
     * @brief Physical address.
     *
     */
    using PhysAddr = Addr<detail::AddrTag::Physical>;
    static_assert(sizeof(PhysAddr) == sizeof(uptr));
    static_assert(alignof(PhysAddr) == alignof(uptr));
    /**
     * @brief Virtual address.
     *
     */
    using VirtAddr = Addr<detail::AddrTag::Virtual>;
    static_assert(sizeof(VirtAddr) == sizeof(uptr));
    static_assert(alignof(VirtAddr) == alignof(uptr));

    /**
     * @brief Represent a range of memory
     *
     * @tparam AddrTag address tag
     */
    template <detail::AddrTag AddrTag>
    class AddrRange {
      public:
        /**
         * @brief Construct an empty address range
         *
         */
        constexpr AddrRange() : m_addr(nullptr), m_size(0) {}
        /**
         * @brief Construct a new address range
         *
         */
        constexpr AddrRange(Addr<AddrTag> addr, size_t size) : m_addr(addr), m_size(size) { NG_ASSERT(size > 0); }
        /**
         * @brief Construct a new address range from start and end
         *
         * @param start Start address
         * @param end Exclusive end address
         * @return constexpr AddrRange
         */
        static constexpr AddrRange FromStartEnd(Addr<AddrTag> start, Addr<AddrTag> end) { return AddrRange(start, end - start); }

        /**
         * @brief Check if the range is empty
         *
         * @return true Range is empty
         * @return false Range contains memory
         */
        constexpr bool IsEmpty() const { return m_size == 0; }

        /**
         * @brief Check if the range is not empty
         *
         * @return true Range contains memory
         * @return false Range is empty
         */
        constexpr bool HasValue() const { return !IsEmpty(); }

        /**
         * @brief Get the starting address of the range
         *
         * @return constexpr Addr<AddrTag>
         */
        constexpr Addr<AddrTag> Start() const { return m_addr; }

        /**
         * @brief Get the size of the range in bytes
         *
         * @return constexpr size_t
         */
        constexpr size_t Size() const { return m_size; }

        /**
         * @brief Get the exclusive end address of the range
         *
         * @return constexpr Addr<AddrTag>
         */
        constexpr Addr<AddrTag> End() const { return m_addr + m_size; }

        /**
         * @brief Check if the range overlaps with another address range
         *
         * @param other Address range
         * @return true Overlaps with other
         * @return false Does not overlap with other
         */
        constexpr bool Overlaps(const AddrRange &other) const { return m_addr < other.m_addr + other.m_size && m_addr + m_size > other.m_addr; }

        /**
         * @brief Check if the range contains the entirety of another address range
         *
         * @param other Address range
         * @return true Range contains other
         * @return false Range does not contain other
         */
        constexpr bool Contains(const AddrRange &other) const { return m_addr <= other.m_addr && m_addr + m_size >= other.m_addr + other.m_size; }

        /**
         * @brief Check if the range contains an address
         *
         * @param addr Address
         * @return true Range contains address
         * @return false Range does not contain address
         */
        constexpr bool Contains(Addr<AddrTag> addr) const { return m_addr <= addr && addr < m_addr + m_size; }

        constexpr bool operator==(const AddrRange &other) const { return m_addr == other.m_addr && m_size == other.m_size; }
        constexpr bool operator!=(const AddrRange &other) const { return !(*this == other); }

        /**
         * @brief Check if the starting address of the range is aligned to the given alignment
         *
         * @param alignment Alignment
         * @return true Address range is aligned
         * @return false Address range is not aligned
         */
        constexpr bool IsAligned(uptr alignment) const { return math::IsAligned(m_addr, alignment); }

        /**
         * @brief Check if the range can be merged with a range to the right of it
         *
         * @param other Address range
         * @return true Range can be merged
         * @return false Range cannot be merged
         */
        constexpr bool CanMergeWithRight(const AddrRange &other) const { return m_addr + m_size == other.m_addr; }
        /**
         * @brief Check if the range can be merged with a range to the left of it
         *
         * @param other Address range
         * @return true Range can be merged
         * @return false Range cannot be merged
         */
        constexpr bool CanMergeWithLeft(const AddrRange &other) const { return m_addr == other.m_addr + other.m_size; }

        /**
         * @brief Check if the range can be merged with another
         *
         * @param other Address range
         * @return true Range can be merged
         * @return false Range cannot be merged
         */
        constexpr bool CanMergeWith(const AddrRange &other) const { return CanMergeWithRight(other) || CanMergeWithLeft(other); }

        /**
         * @brief Return a address range that is the union of the two ranges. If any range is empty, the non-empty range
         * is returned. If both ranges are empty, an empty range is returned.
         *
         * @param other Address range
         * @return constexpr AddrRange Union
         */
        [[nodiscard]] constexpr AddrRange Union(const AddrRange &other) const {
            if (IsEmpty()) {
                return other;
            }
            if (other.IsEmpty()) {
                return *this;
            }
            Addr   start = math::Min(Start(), other.Start());
            size_t size  = math::Max(End(), other.End()) - start;
            return AddrRange(start, size);
        }

        /**
         * @brief Return a address range that is the intersection of the two ranges. If there is no intersection, an
         * empty range is returned.
         *
         * @param other Address range
         * @return constexpr AddrRange Intersection, or empty if there is no intersection
         */
        [[nodiscard]] constexpr AddrRange Intersection(const AddrRange &other) const {
            if (!Overlaps(other)) {
                return AddrRange();
            }
            Addr start = math::Max(Start(), other.Start());
            Addr end   = math::Min(End(), other.End());
            return AddrRange(start, end - start);
        }

        /**
         * @brief Merge the range with another to the right. The other range must be adjacent.
         *
         * @param other Address range
         * @return constexpr Optional<AddrRange> Merged range, or empty if the ranges cannot be merged
         */
        [[nodiscard]] constexpr Optional<AddrRange> MergeWithRight(const AddrRange &other) const {
            if (!CanMergeWithRight(other)) {
                return Optional<AddrRange>::Empty();
            }
            return AddrRange(m_addr, m_size + other.m_size);
        }
        /**
         * @brief Merge the range with another to the left. The other range must be adjacent.
         *
         * @param other Address range
         * @return constexpr Optional<AddrRange> Merged range, or empty if the ranges cannot be merged
         */
        [[nodiscard]] constexpr Optional<AddrRange> MergeWithLeft(const AddrRange &other) const {
            if (!CanMergeWithLeft(other)) {
                return Optional<AddrRange>::Empty();
            }
            return AddrRange(other.m_addr, m_size + other.m_size);
        }

        /**
         * @brief Merge the range with another. The range must be adjacent.
         *
         * @param other Address range
         * @return constexpr Optional<AddrRange> Merged range, or empty if the ranges cannot be merged
         */
        [[nodiscard]] constexpr Optional<AddrRange> MergeWith(const AddrRange &other) const {
            if (CanMergeWithRight(other)) {
                return MergeWithRight(other);
            }
            if (CanMergeWithLeft(other)) {
                return MergeWithLeft(other);
            }
            return Optional<AddrRange>::Empty();
        }

        /**
         * @brief Get the number of whole pages contained in the range
         *
         * @return constexpr size_t
         */
        constexpr size_t NumPagesFloor() const { return m_size / NG_KERN_PAGE_SIZE; }

        /**
         * @brief Get the number of pages required to cover the range
         *
         * @return constexpr size_t Page count
         */
        constexpr size_t NumPagesCeil() const { return math::CeilDiv(m_size, NG_KERN_PAGE_SIZE); }

        /**
         * @brief Get the virtual address range as a span of T with (size / sizeof(T)) elements. Length of range must be a multiple of sizeof(T), and
         * the start must be aligned to alignof(T), otherwise a panic will occur.
         *
         * @tparam T Type
         * @return Span<T> Span
         */
        template <typename T>
        Span<T> AsSpan() const {
            static_assert(AddrTag == detail::AddrTag::Virtual, "Only virtual address ranges can be converted to spans");
            NG_ASSERT_ALIGNED(m_size, sizeof(T));
            NG_ASSERT_ALIGNED(m_addr, alignof(T));
            if (IsEmpty()) {
                return Span<T>();
            }
            return Span<T>(m_addr.template AsPtr<T>(), m_size / sizeof(T));
        }

        /**
         * @brief Convert the address range to a physical address range
         *
         * @return AddrRange<detail::AddrTag::Physical>
         */
        AddrRange<detail::AddrTag::Physical> AsPhysical() const { return AddrRange<detail::AddrTag::Physical>(m_addr.AsPhysical(), m_size); }

        /**
         * @brief Convert the address range to a virtual address range
         *
         * @return AddrRange<detail::AddrTag::Virtual>
         */
        AddrRange<detail::AddrTag::Virtual> AsVirtual() const { return AddrRange<detail::AddrTag::Virtual>(m_addr.AsVirtual(), m_size); }

        /**
         * @brief Fill the address range with a value of type T
         *
         * @tparam T
         * @param value
         */
        template <typename T>
        void Fill(T value) {
            AsVirtual().template AsSpan<T>().Fill(value);
        }

        /**
         * @brief Zero-fill the address range
         *
         */
        void ZeroFill() { AsVirtual().template AsSpan<u8>().ZeroFill(); }

      private:
        Addr<AddrTag> m_addr;
        size_t        m_size;
    };

    /**
     * @brief Range of physical memory
     *
     */
    using PhysAddrRange = AddrRange<detail::AddrTag::Physical>;
    /**
     * @brief Range of virtual memory
     *
     */
    using VirtAddrRange = AddrRange<detail::AddrTag::Virtual>;

}} // namespace ng::kern

/**
 * @brief Assert that addr is page-aligned
 *
 */
#define NG_KERN_ASSERT_PAGE_ALIGNED(addr)       NG_ASSERT_ALIGNED(addr, NG_KERN_PAGE_SIZE)
#define NG_KERN_DEBUG_ASSERT_PAGE_ALIGNED(addr) NG_DEBUG_ASSERT_ALIGNED(addr, NG_KERN_PAGE_SIZE)
