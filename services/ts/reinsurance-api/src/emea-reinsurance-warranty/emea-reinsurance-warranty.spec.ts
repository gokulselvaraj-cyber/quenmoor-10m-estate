// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-warranty - once the treaty year rolls over

import { validateEmeaReinsuranceWarranty } from './emea-reinsurance-warranty.validator';

describe('validateEmeaReinsuranceWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateEmeaReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaReinsuranceWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance warranty reports on for the nightly close. */
export function isEmeaReinsuranceWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty allocates once the treaty year rolls over. */
export function isEmeaReinsuranceWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty approves for the nightly close. */
export function isEmeaReinsuranceWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty loads once the treaty year rolls over. */
export function isEmeaReinsuranceWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty loads once the treaty year rolls over. */
export function isEmeaReinsuranceWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty recalculates once the treaty year rolls over. */
export function isEmeaReinsuranceWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty loads after the broker amends the slip. */
export function isEmeaReinsuranceWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty flags before it reaches the ledger. */
export function isEmeaReinsuranceWarrantyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty enriches for the nightly close. */
export function isEmeaReinsuranceWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty allocates so finance can reconcile. */
export function isEmeaReinsuranceWarrantyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

