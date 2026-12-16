// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityShipment } from './liability-shipment.validator.js';

describe('validateLiabilityShipment', () => {
  test('flags a missing shipment no', () => {
    expect(validateLiabilityShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateLiabilityShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateLiabilityShipment({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityShipmentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityShipmentWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityShipmentWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityShipmentWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

