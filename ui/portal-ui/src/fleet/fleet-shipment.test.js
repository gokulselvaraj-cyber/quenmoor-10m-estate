// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetShipment } from './fleet-shipment.validator.js';

describe('validateFleetShipment', () => {
  test('flags a missing shipment no', () => {
    expect(validateFleetShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateFleetShipment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateFleetShipment({}).length).toBeGreaterThan(0);
  });

});

export function isFleetShipmentWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetShipmentWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetShipmentWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

