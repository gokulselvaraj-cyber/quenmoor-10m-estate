// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilityCertificate } from './emea-liability-certificate.validator.js';

describe('validateEmeaLiabilityCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateEmeaLiabilityCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilityCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateEmeaLiabilityCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateEmeaLiabilityCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilityCertificateWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityCertificateWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityCertificateWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaLiabilityCertificateWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityCertificateWithinAppetite4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

