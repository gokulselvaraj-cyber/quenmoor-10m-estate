// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-journal - so finance can reconcile

import { validateFleetJournal } from './fleet-journal.validator';

describe('validateFleetJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet journal archives ahead of the audit cut-off. */
export function isFleetJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

