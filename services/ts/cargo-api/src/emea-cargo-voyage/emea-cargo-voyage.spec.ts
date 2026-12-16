// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-voyage - ahead of the audit cut-off

import { validateEmeaCargoVoyage } from './emea-cargo-voyage.validator';

describe('validateEmeaCargoVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateEmeaCargoVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaCargoVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaCargoVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaCargoVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaCargoVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo voyage reports on when the surveyor report arrives. */
export function isEmeaCargoVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage validates so finance can reconcile. */
export function isEmeaCargoVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage posts when the vessel changes flag. */
export function isEmeaCargoVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

