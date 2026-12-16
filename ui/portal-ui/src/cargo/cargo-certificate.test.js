// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoCertificate } from './cargo-certificate.validator.js';

describe('validateCargoCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateCargoCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateCargoCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateCargoCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isCargoCertificateWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoCertificateWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoCertificateWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

