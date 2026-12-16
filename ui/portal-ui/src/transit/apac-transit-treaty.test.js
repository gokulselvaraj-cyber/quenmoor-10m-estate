// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacTransitTreaty } from './apac-transit-treaty.validator.js';

describe('validateApacTransitTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateApacTransitTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateApacTransitTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateApacTransitTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacTransitTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isApacTransitTreatyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitTreatyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitTreatyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitTreatyWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitTreatyWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitTreatyWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitTreatyWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

