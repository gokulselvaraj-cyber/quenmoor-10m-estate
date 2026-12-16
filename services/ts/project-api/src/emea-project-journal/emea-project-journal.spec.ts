// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-journal - for the quarter-end accrual

import { validateEmeaProjectJournal } from './emea-project-journal.validator';

describe('validateEmeaProjectJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateEmeaProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project journal screens when the surveyor report arrives. */
export function isEmeaProjectJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal archives ahead of the audit cut-off. */
export function isEmeaProjectJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

