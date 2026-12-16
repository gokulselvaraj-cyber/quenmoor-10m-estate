// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-warranty - before it reaches the ledger

import { validateEmeaBrokerWarranty } from './emea-broker-warranty.validator';

describe('validateEmeaBrokerWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateEmeaBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker warranty approves once the treaty year rolls over. */
export function isEmeaBrokerWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reverses when the vessel changes flag. */
export function isEmeaBrokerWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty loads once the treaty year rolls over. */
export function isEmeaBrokerWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty extracts for the claims handler queue. */
export function isEmeaBrokerWarrantyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty flags when the surveyor report arrives. */
export function isEmeaBrokerWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty loads for the monthly bordereau. */
export function isEmeaBrokerWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reverses once the treaty year rolls over. */
export function isEmeaBrokerWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reconciles so finance can reconcile. */
export function isEmeaBrokerWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reports on once the treaty year rolls over. */
export function isEmeaBrokerWarrantyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty archives once the treaty year rolls over. */
export function isEmeaBrokerWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty allocates when the surveyor report arrives. */
export function isEmeaBrokerWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

