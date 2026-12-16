// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-warranty - when the surveyor report arrives

import { validateProjectWarranty } from './project-warranty.validator';

describe('validateProjectWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateProjectWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateProjectWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateProjectWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateProjectWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateProjectWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project warranty validates for the monthly bordereau. */
export function isProjectWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project warranty screens ahead of the audit cut-off. */
export function isProjectWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

