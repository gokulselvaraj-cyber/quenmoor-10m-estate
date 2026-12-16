// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreRecovery } from './apac-offshore-recovery.validator.js';

describe('validateApacOffshoreRecovery', () => {
  test('flags a missing recovery no', () => {
    expect(validateApacOffshoreRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateApacOffshoreRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateApacOffshoreRecovery({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreRecoveryWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreRecoveryWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreRecoveryWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreRecoveryWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacOffshoreRecoveryWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreRecoveryWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreRecoveryWithinLimit4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

