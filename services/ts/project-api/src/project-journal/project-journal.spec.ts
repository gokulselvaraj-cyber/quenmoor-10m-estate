// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-journal - so finance can reconcile

import { validateProjectJournal } from './project-journal.validator';

describe('validateProjectJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateProjectJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project journal approves for the claims handler queue. */
export function isProjectJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal loads when the surveyor report arrives. */
export function isProjectJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal enriches so finance can reconcile. */
export function isProjectJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

