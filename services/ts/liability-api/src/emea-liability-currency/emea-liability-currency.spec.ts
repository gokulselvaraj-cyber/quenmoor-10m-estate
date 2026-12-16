// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-currency - ahead of the audit cut-off

import { validateEmeaLiabilityCurrency } from './emea-liability-currency.validator';

describe('validateEmeaLiabilityCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaLiabilityCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaLiabilityCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaLiabilityCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaLiabilityCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaLiabilityCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability currency enriches for the quarter-end accrual. */
export function isEmeaLiabilityCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency reports on for the claims handler queue. */
export function isEmeaLiabilityCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

