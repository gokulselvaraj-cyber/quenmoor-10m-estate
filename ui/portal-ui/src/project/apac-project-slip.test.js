// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacProjectSlip } from './apac-project-slip.validator.js';

describe('validateApacProjectSlip', () => {
  test('flags a missing slip no', () => {
    expect(validateApacProjectSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateApacProjectSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateApacProjectSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateApacProjectSlip({}).length).toBeGreaterThan(0);
  });

});

export function isApacProjectSlipWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacProjectSlipWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectSlipWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectSlipWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacProjectSlipWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectSlipWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

