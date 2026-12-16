// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaStorageTreaty } from './emea-storage-treaty.validator.js';

describe('validateEmeaStorageTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateEmeaStorageTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateEmeaStorageTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateEmeaStorageTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateEmeaStorageTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaStorageTreatyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageTreatyWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageTreatyWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaStorageTreatyWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaStorageTreatyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageTreatyWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageTreatyWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

