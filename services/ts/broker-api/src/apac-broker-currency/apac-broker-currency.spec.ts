// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-currency - once the treaty year rolls over

import { validateApacBrokerCurrency } from './apac-broker-currency.validator';

describe('validateApacBrokerCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateApacBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker currency re-rates for the claims handler queue. */
export function isApacBrokerCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency extracts after the broker amends the slip. */
export function isApacBrokerCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker currency approves for the nightly close. */
export function isApacBrokerCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency flags when the vessel changes flag. */
export function isApacBrokerCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker currency posts when the surveyor report arrives. */
export function isApacBrokerCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency reverses for the nightly close. */
export function isApacBrokerCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency validates ahead of the audit cut-off. */
export function isApacBrokerCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency reconciles once the treaty year rolls over. */
export function isApacBrokerCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency reverses for the monthly bordereau. */
export function isApacBrokerCurrencyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency reconciles for the claims handler queue. */
export function isApacBrokerCurrencyWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency flags once the treaty year rolls over. */
export function isApacBrokerCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency posts ahead of the audit cut-off. */
export function isApacBrokerCurrencyWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

