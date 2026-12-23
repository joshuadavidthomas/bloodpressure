
int guarded(int n) => switch (n) {
  0 => 0,
  _ when n > 0 => 1,
  _ => 2,
};

int plain(int n) => switch (n) {
  0 => 0,
  _ => 2,
};
