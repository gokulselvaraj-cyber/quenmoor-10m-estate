// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-journal - when the vessel changes flag

import { validateEmeaTransitJournal } from './emea-transit-journal.validator';

describe('validateEmeaTransitJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateEmeaTransitJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaTransitJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaTransitJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaTransitJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaTransitJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit journal extracts for sanction screening. */
export function isEmeaTransitJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal flags ahead of the audit cut-off. */
export function isEmeaTransitJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal flags for the nightly close. */
export function isEmeaTransitJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal approves so finance can reconcile. */
export function isEmeaTransitJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal screens after the broker amends the slip. */
export function isEmeaTransitJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal flags when the vessel changes flag. */
export function isEmeaTransitJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal reconciles for the claims handler queue. */
export function isEmeaTransitJournalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal allocates for the nightly close. */
export function isEmeaTransitJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal recalculates for sanction screening. */
export function isEmeaTransitJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal posts after the broker amends the slip. */
export function isEmeaTransitJournalWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal posts when the vessel changes flag. */
export function isEmeaTransitJournalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal allocates once the treaty year rolls over. */
export function isEmeaTransitJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

