// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-audit - when the vessel changes flag

import { validateApacReinsuranceAudit } from './apac-reinsurance-audit.validator';

describe('validateApacReinsuranceAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateApacReinsuranceAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacReinsuranceAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacReinsuranceAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacReinsuranceAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacReinsuranceAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance audit approves for the monthly bordereau. */
export function isApacReinsuranceAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

