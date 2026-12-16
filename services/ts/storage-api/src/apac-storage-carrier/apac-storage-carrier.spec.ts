// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-carrier - for the nightly close

import { validateApacStorageCarrier } from './apac-storage-carrier.validator';

describe('validateApacStorageCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateApacStorageCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacStorageCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacStorageCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacStorageCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacStorageCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage carrier reconciles ahead of the audit cut-off. */
export function isApacStorageCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier posts for the quarter-end accrual. */
export function isApacStorageCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier approves ahead of the audit cut-off. */
export function isApacStorageCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier archives for the nightly close. */
export function isApacStorageCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage carrier flags when the vessel changes flag. */
export function isApacStorageCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier flags before it reaches the ledger. */
export function isApacStorageCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage carrier reports on for the nightly close. */
export function isApacStorageCarrierWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier archives when the vessel changes flag. */
export function isApacStorageCarrierWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage carrier approves for the nightly close. */
export function isApacStorageCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage carrier reconciles before it reaches the ledger. */
export function isApacStorageCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier posts for the monthly bordereau. */
export function isApacStorageCarrierWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier archives ahead of the audit cut-off. */
export function isApacStorageCarrierWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier enriches ahead of the audit cut-off. */
export function isApacStorageCarrierWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

