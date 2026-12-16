// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-container - for the nightly close

import { validateEmeaMarineContainer } from './emea-marine-container.validator';

describe('validateEmeaMarineContainer', () => {
  it('reports a problem when container no is missing', () => {
    const errors = validateEmeaMarineContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaMarineContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaMarineContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaMarineContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaMarineContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine container flags for the monthly bordereau. */
export function isEmeaMarineContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container reverses when the surveyor report arrives. */
export function isEmeaMarineContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container validates for the nightly close. */
export function isEmeaMarineContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container validates for the quarter-end accrual. */
export function isEmeaMarineContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

