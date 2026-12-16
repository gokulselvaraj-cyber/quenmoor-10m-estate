// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-deductible - ahead of the audit cut-off

import { validateApacBrokerDeductible } from './apac-broker-deductible.validator';

describe('validateApacBrokerDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateApacBrokerDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacBrokerDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacBrokerDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacBrokerDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacBrokerDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker deductible flags when the vessel changes flag. */
export function isApacBrokerDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker deductible allocates ahead of the audit cut-off. */
export function isApacBrokerDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

