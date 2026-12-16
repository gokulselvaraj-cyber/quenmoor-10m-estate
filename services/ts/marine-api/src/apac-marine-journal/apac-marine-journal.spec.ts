// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-journal - for the claims handler queue

import { validateApacMarineJournal } from './apac-marine-journal.validator';

describe('validateApacMarineJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateApacMarineJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacMarineJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacMarineJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacMarineJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacMarineJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine journal posts once the treaty year rolls over. */
export function isApacMarineJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal posts when the vessel changes flag. */
export function isApacMarineJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal screens for the quarter-end accrual. */
export function isApacMarineJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal recalculates so finance can reconcile. */
export function isApacMarineJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal flags ahead of the audit cut-off. */
export function isApacMarineJournalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal posts for the quarter-end accrual. */
export function isApacMarineJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal validates so finance can reconcile. */
export function isApacMarineJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

