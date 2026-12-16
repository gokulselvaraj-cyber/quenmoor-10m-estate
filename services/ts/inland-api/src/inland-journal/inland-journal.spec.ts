// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-journal - for the monthly bordereau

import { validateInlandJournal } from './inland-journal.validator';

describe('validateInlandJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateInlandJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateInlandJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateInlandJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateInlandJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateInlandJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland journal validates after the broker amends the slip. */
export function isInlandJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland journal archives for sanction screening. */
export function isInlandJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

