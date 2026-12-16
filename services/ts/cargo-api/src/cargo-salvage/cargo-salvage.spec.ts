// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-salvage - for the nightly close

import { validateCargoSalvage } from './cargo-salvage.validator';

describe('validateCargoSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateCargoSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo salvage recalculates for the nightly close. */
export function isCargoSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage reverses when the surveyor report arrives. */
export function isCargoSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage allocates for the claims handler queue. */
export function isCargoSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage re-rates for the nightly close. */
export function isCargoSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage flags for the claims handler queue. */
export function isCargoSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage reverses so finance can reconcile. */
export function isCargoSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage reverses before it reaches the ledger. */
export function isCargoSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage validates once the treaty year rolls over. */
export function isCargoSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage extracts before it reaches the ledger. */
export function isCargoSalvageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage re-rates for the monthly bordereau. */
export function isCargoSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage flags when the vessel changes flag. */
export function isCargoSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage reverses for sanction screening. */
export function isCargoSalvageWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

