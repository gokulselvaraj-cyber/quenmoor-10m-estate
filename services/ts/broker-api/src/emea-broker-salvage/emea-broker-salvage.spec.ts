// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-salvage - when the vessel changes flag

import { validateEmeaBrokerSalvage } from './emea-broker-salvage.validator';

describe('validateEmeaBrokerSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateEmeaBrokerSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaBrokerSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaBrokerSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaBrokerSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaBrokerSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker salvage archives after the broker amends the slip. */
export function isEmeaBrokerSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage approves so finance can reconcile. */
export function isEmeaBrokerSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reports on when the vessel changes flag. */
export function isEmeaBrokerSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles for sanction screening. */
export function isEmeaBrokerSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage posts ahead of the audit cut-off. */
export function isEmeaBrokerSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage loads so finance can reconcile. */
export function isEmeaBrokerSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles when the vessel changes flag. */
export function isEmeaBrokerSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage allocates before it reaches the ledger. */
export function isEmeaBrokerSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage enriches for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

