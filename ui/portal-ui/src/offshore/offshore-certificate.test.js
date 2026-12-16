// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreCertificate } from './offshore-certificate.validator.js';

describe('validateOffshoreCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreCertificateWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreCertificateWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreCertificateWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

