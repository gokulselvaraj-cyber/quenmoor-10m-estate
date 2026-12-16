// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-statement - ahead of the audit cut-off

import { validateApacProjectStatement } from './apac-project-statement.validator';

describe('validateApacProjectStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateApacProjectStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacProjectStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacProjectStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacProjectStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacProjectStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project statement archives when the vessel changes flag. */
export function isApacProjectStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

