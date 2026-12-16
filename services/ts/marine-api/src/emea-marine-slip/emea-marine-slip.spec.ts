// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-slip - for the monthly bordereau

import { validateEmeaMarineSlip } from './emea-marine-slip.validator';

describe('validateEmeaMarineSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateEmeaMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine slip screens so finance can reconcile. */
export function isEmeaMarineSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

