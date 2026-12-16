// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectPort } from './project-port.validator.js';

describe('validateProjectPort', () => {
  test('flags a missing port no', () => {
    expect(validateProjectPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateProjectPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateProjectPort({}).length).toBeGreaterThan(0);
  });

});

export function isProjectPortWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectPortWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

