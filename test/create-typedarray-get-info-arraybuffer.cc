#include <assert.h>
#include <js.h>
#include <uv.h>

#include <jstl.h>

int
main() {
  int e;

  uv_loop_t *loop = uv_default_loop();

  js_platform_t *platform;
  e = js_create_platform(loop, NULL, &platform);
  assert(e == 0);

  js_env_t *env;
  e = js_create_env(loop, platform, NULL, &env);
  assert(e == 0);

  js_handle_scope_t *scope;
  e = js_open_handle_scope(env, &scope);
  assert(e == 0);

  uint8_t *backing;
  js_arraybuffer_t arraybuffer;
  e = js_create_arraybuffer(env, 8, backing, arraybuffer);
  assert(e == 0);

  js_typedarray_t<uint16_t> typedarray;
  e = js_create_typedarray(env, 2, arraybuffer, 2, typedarray);
  assert(e == 0);

  {
    uint16_t *data;
    size_t len;
    js_arraybuffer_t result;
    size_t offset;
    e = js_get_typedarray_info(env, typedarray, data, len, result, offset);
    assert(e == 0);

    assert(len == 2);
    assert(offset == 2);
    assert(reinterpret_cast<uint8_t *>(data) == backing + 2);

    bool equal;
    e = js_strict_equals(env, static_cast<js_value_t *>(result), static_cast<js_value_t *>(arraybuffer), &equal);
    assert(e == 0);

    assert(equal);
  }
  {
    uint8_t *data;
    size_t len;
    js_arraybuffer_t result;
    size_t offset;
    e = js_get_typedarray_info(env, js_typedarray_t<>(static_cast<js_value_t *>(typedarray)), data, len, result, offset);
    assert(e == 0);

    assert(len == 4);
    assert(offset == 2);
    assert(data == backing + 2);
  }

  e = js_close_handle_scope(env, scope);
  assert(e == 0);

  e = js_destroy_env(env);
  assert(e == 0);

  e = js_destroy_platform(platform);
  assert(e == 0);

  e = uv_run(loop, UV_RUN_DEFAULT);
  assert(e == 0);
}
