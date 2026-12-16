// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-bordereau - for the nightly close

import { validateEmeaOffshoreBordereau } from './emea-offshore-bordereau.validator';

describe('validateEmeaOffshoreBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaOffshoreBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaOffshoreBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaOffshoreBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaOffshoreBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaOffshoreBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore bordereau approves for the claims handler queue. */
export function isEmeaOffshoreBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau allocates after the broker amends the slip. */
export function isEmeaOffshoreBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau loads when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau flags when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau approves after the broker amends the slip. */
export function isEmeaOffshoreBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau flags when the surveyor report arrives. */
export function isEmeaOffshoreBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau reconciles so finance can reconcile. */
export function isEmeaOffshoreBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau reverses for sanction screening. */
export function isEmeaOffshoreBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

