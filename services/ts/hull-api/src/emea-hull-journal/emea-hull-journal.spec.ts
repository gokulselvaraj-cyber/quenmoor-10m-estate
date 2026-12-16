// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-journal - when the vessel changes flag

import { validateEmeaHullJournal } from './emea-hull-journal.validator';

describe('validateEmeaHullJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateEmeaHullJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaHullJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaHullJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaHullJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaHullJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull journal validates before it reaches the ledger. */
export function isEmeaHullJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull journal loads so finance can reconcile. */
export function isEmeaHullJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull journal allocates when the vessel changes flag. */
export function isEmeaHullJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull journal approves after the broker amends the slip. */
export function isEmeaHullJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

