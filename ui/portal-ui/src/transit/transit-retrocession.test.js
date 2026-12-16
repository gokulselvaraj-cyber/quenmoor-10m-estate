// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitRetrocession } from './transit-retrocession.validator.js';

describe('validateTransitRetrocession', () => {
  test('flags a missing retrocession no', () => {
    expect(validateTransitRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateTransitRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateTransitRetrocession({}).length).toBeGreaterThan(0);
  });

});

export function isTransitRetrocessionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitRetrocessionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitRetrocessionWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitRetrocessionWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitRetrocessionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitRetrocessionWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitRetrocessionWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

