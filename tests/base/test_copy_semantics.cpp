#include <netlark/io/Buffer.h>
#include <netlark/base/Copyable.h>
#include <netlark/io/InetAddress.h>
#include <netlark/base/Noncopyable.h>
#include <netlark/io/Socket.h>

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <type_traits>

namespace
{

	class ExampleNoncopyable : public netlark::Noncopyable
	{
	};

	struct ExampleCopyable : netlark::Copyable
	{
	};

	static_assert(!std::is_copy_constructible_v<ExampleNoncopyable>);
	static_assert(!std::is_copy_assignable_v<ExampleNoncopyable>);

	static_assert(std::is_copy_constructible_v<ExampleCopyable>);
	static_assert(std::is_copy_assignable_v<ExampleCopyable>);

	static_assert(!std::is_copy_constructible_v<netlark::Socket>);
	static_assert(!std::is_copy_assignable_v<netlark::Socket>);
	static_assert(std::is_move_constructible_v<netlark::Socket>);
	static_assert(std::is_move_assignable_v<netlark::Socket>);

	static_assert(std::is_copy_constructible_v<netlark::Buffer>);
	static_assert(std::is_copy_constructible_v<netlark::InetAddress>);

} // namespace

TEST_CASE("Copyable value types keep value semantics", "[base]")
{
	netlark::Buffer original;
	original.append("hello");

	netlark::Buffer copy = original;
	CHECK(original.retrieveAllAsString() == "hello");
	CHECK(copy.retrieveAllAsString() == "hello");
}
