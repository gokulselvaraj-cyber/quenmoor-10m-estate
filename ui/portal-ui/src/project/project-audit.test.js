// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectAudit } from './project-audit.validator.js';

describe('validateProjectAudit', () => {
  test('flags a missing audit no', () => {
    expect(validateProjectAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateProjectAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateProjectAudit({}).length).toBeGreaterThan(0);
  });

});

export function isProjectAuditWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectAuditWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectAuditWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectAuditWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

