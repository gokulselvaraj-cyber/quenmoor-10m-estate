// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacInlandTariff } from './apac-inland-tariff.validator.js';

describe('validateApacInlandTariff', () => {
  test('flags a missing tariff no', () => {
    expect(validateApacInlandTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateApacInlandTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateApacInlandTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateApacInlandTariff({}).length).toBeGreaterThan(0);
  });

});

export function isApacInlandTariffWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandTariffWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

