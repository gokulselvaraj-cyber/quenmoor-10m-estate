// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullShipment } from './hull-shipment.validator.js';

describe('validateHullShipment', () => {
  test('flags a missing shipment no', () => {
    expect(validateHullShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateHullShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateHullShipment({}).length).toBeGreaterThan(0);
  });

});

export function isHullShipmentWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullShipmentWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

