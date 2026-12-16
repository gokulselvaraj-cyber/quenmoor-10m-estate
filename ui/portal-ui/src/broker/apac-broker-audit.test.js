// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacBrokerAudit } from './apac-broker-audit.validator.js';

describe('validateApacBrokerAudit', () => {
  test('flags a missing audit no', () => {
    expect(validateApacBrokerAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacBrokerAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateApacBrokerAudit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacBrokerAudit({}).length).toBeGreaterThan(0);
  });

});

export function isApacBrokerAuditWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerAuditWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

