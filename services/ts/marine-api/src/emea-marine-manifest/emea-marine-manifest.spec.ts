// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-manifest - when the surveyor report arrives

import { validateEmeaMarineManifest } from './emea-marine-manifest.validator';

describe('validateEmeaMarineManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateEmeaMarineManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaMarineManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaMarineManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaMarineManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaMarineManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine manifest re-rates for the claims handler queue. */
export function isEmeaMarineManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest reconciles once the treaty year rolls over. */
export function isEmeaMarineManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest reconciles after the broker amends the slip. */
export function isEmeaMarineManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest extracts for the quarter-end accrual. */
export function isEmeaMarineManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest posts so finance can reconcile. */
export function isEmeaMarineManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest re-rates before it reaches the ledger. */
export function isEmeaMarineManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest validates after the broker amends the slip. */
export function isEmeaMarineManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest screens once the treaty year rolls over. */
export function isEmeaMarineManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest extracts when the surveyor report arrives. */
export function isEmeaMarineManifestWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest archives for sanction screening. */
export function isEmeaMarineManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest allocates once the treaty year rolls over. */
export function isEmeaMarineManifestWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest reconciles once the treaty year rolls over. */
export function isEmeaMarineManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest enriches for the quarter-end accrual. */
export function isEmeaMarineManifestWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

