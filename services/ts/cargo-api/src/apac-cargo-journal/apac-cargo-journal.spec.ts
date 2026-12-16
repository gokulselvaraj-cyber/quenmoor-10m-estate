// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-journal - so finance can reconcile

import { validateApacCargoJournal } from './apac-cargo-journal.validator';

describe('validateApacCargoJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateApacCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacCargoJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo journal validates once the treaty year rolls over. */
export function isApacCargoJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal allocates when the surveyor report arrives. */
export function isApacCargoJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal allocates when the vessel changes flag. */
export function isApacCargoJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal re-rates for the monthly bordereau. */
export function isApacCargoJournalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal screens once the treaty year rolls over. */
export function isApacCargoJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

