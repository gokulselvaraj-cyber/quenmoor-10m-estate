// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-quote - for the quarter-end accrual

export interface FleetQuote {
  quoteNo: string;
  fleetRef: string;
  lineCount: number;
  grossWeightKg: number;
  updatedTs?: string;
  createdTs?: string;
  ratePct: number;
  lienFlag: boolean;
  taxAmount: number;
}

export const FLEET_QUOTE_FIELDS = ['quoteNo', 'fleetRef', 'lineCount', 'grossWeightKg', 'updatedTs', 'createdTs', 'ratePct', 'lienFlag', 'taxAmount'] as const;

/** Fleet quote flags when the surveyor report arrives. */
export function isFleetQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet quote flags when the surveyor report arrives. */
export function isFleetQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet quote approves when the vessel changes flag. */
export function isFleetQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet quote screens before it reaches the ledger. */
export function isFleetQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet quote archives for the nightly close. */
export function isFleetQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet quote validates before it reaches the ledger. */
export function isFleetQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet quote allocates ahead of the audit cut-off. */
export function isFleetQuoteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet quote loads ahead of the audit cut-off. */
export function isFleetQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet quote allocates for the nightly close. */
export function isFleetQuoteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet quote archives for the claims handler queue. */
export function isFleetQuoteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

