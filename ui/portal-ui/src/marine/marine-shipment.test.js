// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineShipment } from './marine-shipment.validator.js';

describe('validateMarineShipment', () => {
  test('flags a missing shipment no', () => {
    expect(validateMarineShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateMarineShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateMarineShipment({}).length).toBeGreaterThan(0);
  });

});

export function isMarineShipmentWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineShipmentWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineShipmentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineShipmentWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineShipmentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineShipmentWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

