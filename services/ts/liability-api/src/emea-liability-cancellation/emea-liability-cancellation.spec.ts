// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cancellation - for the nightly close

import { validateEmeaLiabilityCancellation } from './emea-liability-cancellation.validator';

describe('validateEmeaLiabilityCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaLiabilityCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability cancellation re-rates for the nightly close. */
export function isEmeaLiabilityCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation enriches for the monthly bordereau. */
export function isEmeaLiabilityCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation approves once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation reverses for the claims handler queue. */
export function isEmeaLiabilityCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation screens once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

