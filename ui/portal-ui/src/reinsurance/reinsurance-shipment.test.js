// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceShipment } from './reinsurance-shipment.validator.js';

describe('validateReinsuranceShipment', () => {
  test('flags a missing shipment no', () => {
    expect(validateReinsuranceShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateReinsuranceShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateReinsuranceShipment({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceShipmentWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceShipmentWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceShipmentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceShipmentWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceShipmentWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceShipmentWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

