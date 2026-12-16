// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-salvage - for the nightly close

import { validateEmeaCargoSalvage } from './emea-cargo-salvage.validator';

describe('validateEmeaCargoSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateEmeaCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo salvage enriches for the monthly bordereau. */
export function isEmeaCargoSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage validates when the surveyor report arrives. */
export function isEmeaCargoSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage flags when the surveyor report arrives. */
export function isEmeaCargoSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

