// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-premium - when the surveyor report arrives

import { validateEmeaBrokerPremium } from './emea-broker-premium.validator';

describe('validateEmeaBrokerPremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateEmeaBrokerPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaBrokerPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaBrokerPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaBrokerPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaBrokerPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker premium extracts before it reaches the ledger. */
export function isEmeaBrokerPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker premium reverses once the treaty year rolls over. */
export function isEmeaBrokerPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium flags for the claims handler queue. */
export function isEmeaBrokerPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

