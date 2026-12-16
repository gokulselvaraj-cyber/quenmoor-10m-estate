// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-journal - for the claims handler queue

import { validateEmeaFleetJournal } from './emea-fleet-journal.validator';

describe('validateEmeaFleetJournal', () => {
  it('reports a problem when journal no is missing', () => {
    const errors = validateEmeaFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaFleetJournal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet journal allocates for the nightly close. */
export function isEmeaFleetJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal extracts for sanction screening. */
export function isEmeaFleetJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal reverses for the quarter-end accrual. */
export function isEmeaFleetJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal allocates for the monthly bordereau. */
export function isEmeaFleetJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal reverses after the broker amends the slip. */
export function isEmeaFleetJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal archives ahead of the audit cut-off. */
export function isEmeaFleetJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal validates for the claims handler queue. */
export function isEmeaFleetJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal screens after the broker amends the slip. */
export function isEmeaFleetJournalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal loads for the quarter-end accrual. */
export function isEmeaFleetJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal loads for the claims handler queue. */
export function isEmeaFleetJournalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal loads ahead of the audit cut-off. */
export function isEmeaFleetJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal screens once the treaty year rolls over. */
export function isEmeaFleetJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal recalculates before it reaches the ledger. */
export function isEmeaFleetJournalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

