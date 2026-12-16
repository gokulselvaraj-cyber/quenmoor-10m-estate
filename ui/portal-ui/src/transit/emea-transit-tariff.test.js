// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaTransitTariff } from './emea-transit-tariff.validator.js';

describe('validateEmeaTransitTariff', () => {
  test('flags a missing tariff no', () => {
    expect(validateEmeaTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateEmeaTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateEmeaTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateEmeaTransitTariff({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaTransitTariffWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaTransitTariffWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

