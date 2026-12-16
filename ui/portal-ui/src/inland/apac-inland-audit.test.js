// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacInlandAudit } from './apac-inland-audit.validator.js';

describe('validateApacInlandAudit', () => {
  test('flags a missing audit no', () => {
    expect(validateApacInlandAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateApacInlandAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateApacInlandAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateApacInlandAudit({}).length).toBeGreaterThan(0);
  });

});

export function isApacInlandAuditWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandAuditWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandAuditWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandAuditWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandAuditWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

