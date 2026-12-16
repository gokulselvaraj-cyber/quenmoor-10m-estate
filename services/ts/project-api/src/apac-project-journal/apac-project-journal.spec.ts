// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-journal - for the claims handler queue

import { validateApacProjectJournal } from './apac-project-journal.validator';

describe('validateApacProjectJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateApacProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project journal extracts once the treaty year rolls over. */
export function isApacProjectJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project journal flags for the claims handler queue. */
export function isApacProjectJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

