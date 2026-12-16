// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-lineslip - for the monthly bordereau

import { validateEmeaCargoLineslip } from './emea-cargo-lineslip.validator';

describe('validateEmeaCargoLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaCargoLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaCargoLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaCargoLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaCargoLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaCargoLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo lineslip re-rates after the broker amends the slip. */
export function isEmeaCargoLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip screens once the treaty year rolls over. */
export function isEmeaCargoLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip reverses for the monthly bordereau. */
export function isEmeaCargoLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip allocates for the claims handler queue. */
export function isEmeaCargoLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip extracts for the monthly bordereau. */
export function isEmeaCargoLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

