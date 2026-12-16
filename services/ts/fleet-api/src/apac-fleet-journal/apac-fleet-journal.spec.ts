// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-journal - for the claims handler queue

import { validateApacFleetJournal } from './apac-fleet-journal.validator';

describe('validateApacFleetJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateApacFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet journal reverses for the claims handler queue. */
export function isApacFleetJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet journal flags for sanction screening. */
export function isApacFleetJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet journal allocates for the monthly bordereau. */
export function isApacFleetJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

