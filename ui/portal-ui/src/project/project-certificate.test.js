// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectCertificate } from './project-certificate.validator.js';

describe('validateProjectCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateProjectCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateProjectCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateProjectCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isProjectCertificateWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectCertificateWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectCertificateWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectCertificateWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

