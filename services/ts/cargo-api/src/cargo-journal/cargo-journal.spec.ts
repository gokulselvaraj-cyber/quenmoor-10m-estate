// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-journal - when the vessel changes flag

import { validateCargoJournal } from './cargo-journal.validator';

describe('validateCargoJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo journal re-rates after the broker amends the slip. */
export function isCargoJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo journal approves for the quarter-end accrual. */
export function isCargoJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

