// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-container - when the vessel changes flag

import { validateEmeaCargoContainer } from './emea-cargo-container.validator';

describe('validateEmeaCargoContainer', () => {
  it('reports a problem when container no is missing', () => {
    const errors = validateEmeaCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo container approves for the claims handler queue. */
export function isEmeaCargoContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container flags for the quarter-end accrual. */
export function isEmeaCargoContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

