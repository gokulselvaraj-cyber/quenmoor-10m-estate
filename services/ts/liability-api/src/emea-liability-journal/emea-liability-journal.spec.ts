// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-journal - for the claims handler queue

import { validateEmeaLiabilityJournal } from './emea-liability-journal.validator';

describe('validateEmeaLiabilityJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateEmeaLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaLiabilityJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability journal approves when the vessel changes flag. */
export function isEmeaLiabilityJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal reconciles for the nightly close. */
export function isEmeaLiabilityJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal screens ahead of the audit cut-off. */
export function isEmeaLiabilityJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

