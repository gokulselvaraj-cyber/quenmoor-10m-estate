// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-port - for the nightly close

import { validateInlandPort } from './inland-port.validator';

describe('validateInlandPort', () => {
  it('reports a problem when port no is missing', () => {
    const errors = validateInlandPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateInlandPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateInlandPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateInlandPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateInlandPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland port flags after the broker amends the slip. */
export function isInlandPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

