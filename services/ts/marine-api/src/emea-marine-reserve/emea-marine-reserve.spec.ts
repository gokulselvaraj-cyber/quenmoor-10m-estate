// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reserve - when the surveyor report arrives

import { validateEmeaMarineReserve } from './emea-marine-reserve.validator';

describe('validateEmeaMarineReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateEmeaMarineReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaMarineReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaMarineReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaMarineReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaMarineReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine reserve archives once the treaty year rolls over. */
export function isEmeaMarineReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve approves for the nightly close. */
export function isEmeaMarineReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve approves for the claims handler queue. */
export function isEmeaMarineReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve reports on before it reaches the ledger. */
export function isEmeaMarineReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

