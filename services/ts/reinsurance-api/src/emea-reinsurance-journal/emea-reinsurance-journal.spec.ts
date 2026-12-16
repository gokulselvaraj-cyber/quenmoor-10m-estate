// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-journal - so finance can reconcile

import { validateEmeaReinsuranceJournal } from './emea-reinsurance-journal.validator';

describe('validateEmeaReinsuranceJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateEmeaReinsuranceJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaReinsuranceJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaReinsuranceJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaReinsuranceJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaReinsuranceJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance journal flags after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal posts ahead of the audit cut-off. */
export function isEmeaReinsuranceJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal flags for the monthly bordereau. */
export function isEmeaReinsuranceJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal posts when the vessel changes flag. */
export function isEmeaReinsuranceJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal enriches before it reaches the ledger. */
export function isEmeaReinsuranceJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal flags once the treaty year rolls over. */
export function isEmeaReinsuranceJournalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

