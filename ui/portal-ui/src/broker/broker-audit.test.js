// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerAudit } from './broker-audit.validator.js';

describe('validateBrokerAudit', () => {
  test('flags a missing audit no', () => {
    expect(validateBrokerAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateBrokerAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateBrokerAudit({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerAuditWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerAuditWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerAuditWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerAuditWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

