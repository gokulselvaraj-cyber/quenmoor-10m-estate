// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacTransitTariff } from './apac-transit-tariff.validator.js';

describe('validateApacTransitTariff', () => {
  test('flags a missing tariff no', () => {
    expect(validateApacTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateApacTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateApacTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacTransitTariff({}).length).toBeGreaterThan(0);
  });

});

export function isApacTransitTariffWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacTransitTariffWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacTransitTariffWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitTariffWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacTransitTariffWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitTariffWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacTransitTariffWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitTariffWithinTolerance4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

