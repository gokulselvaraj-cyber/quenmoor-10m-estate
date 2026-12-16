// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-retrocession - when the vessel changes flag

import { validateEmeaLiabilityRetrocession } from './emea-liability-retrocession.validator';

describe('validateEmeaLiabilityRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateEmeaLiabilityRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaLiabilityRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaLiabilityRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaLiabilityRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaLiabilityRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability retrocession screens ahead of the audit cut-off. */
export function isEmeaLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession reverses ahead of the audit cut-off. */
export function isEmeaLiabilityRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession loads for the claims handler queue. */
export function isEmeaLiabilityRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession enriches for sanction screening. */
export function isEmeaLiabilityRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession extracts when the surveyor report arrives. */
export function isEmeaLiabilityRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession flags before it reaches the ledger. */
export function isEmeaLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession loads ahead of the audit cut-off. */
export function isEmeaLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityRetrocessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession extracts for the monthly bordereau. */
export function isEmeaLiabilityRetrocessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession loads once the treaty year rolls over. */
export function isEmeaLiabilityRetrocessionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession re-rates before it reaches the ledger. */
export function isEmeaLiabilityRetrocessionWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession extracts for the monthly bordereau. */
export function isEmeaLiabilityRetrocessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

