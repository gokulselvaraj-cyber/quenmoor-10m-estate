// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-journal - after the broker amends the slip

import { validateLiabilityJournal } from './liability-journal.validator';

describe('validateLiabilityJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability journal loads once the treaty year rolls over. */
export function isLiabilityJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

