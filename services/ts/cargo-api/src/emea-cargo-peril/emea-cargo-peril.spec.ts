// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-peril - for the nightly close

import { validateEmeaCargoPeril } from './emea-cargo-peril.validator';

describe('validateEmeaCargoPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateEmeaCargoPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaCargoPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaCargoPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaCargoPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaCargoPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo peril reverses once the treaty year rolls over. */
export function isEmeaCargoPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo peril extracts for the nightly close. */
export function isEmeaCargoPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo peril archives for sanction screening. */
export function isEmeaCargoPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo peril extracts after the broker amends the slip. */
export function isEmeaCargoPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo peril allocates once the treaty year rolls over. */
export function isEmeaCargoPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

