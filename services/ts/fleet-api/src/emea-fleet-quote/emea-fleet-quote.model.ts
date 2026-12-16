// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-quote - ahead of the audit cut-off

export interface EmeaFleetQuote {
  quoteNo: string;
  fleetRef: string;
  perilCode: string;
  surveyorRef: string;
  countryCode: string;
  grossAmount: number;
  approvedFlag: boolean;
  portOfDischarge: string;
  grossWeightKg: number;
  settlementDate: string;
  contactEmail: string;
  ratePct: number;
  lineCount: number;
  priority: number;
}

export const EMEA_FLEET_QUOTE_FIELDS = ['quoteNo', 'fleetRef', 'perilCode', 'surveyorRef', 'countryCode', 'grossAmount', 'approvedFlag', 'portOfDischarge', 'grossWeightKg', 'settlementDate', 'contactEmail', 'ratePct', 'lineCount', 'priority'] as const;

/** Emea fleet quote extracts for the claims handler queue. */
export function isEmeaFleetQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote screens when the vessel changes flag. */
export function isEmeaFleetQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote archives for the quarter-end accrual. */
export function isEmeaFleetQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote posts for sanction screening. */
export function isEmeaFleetQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote recalculates before it reaches the ledger. */
export function isEmeaFleetQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote posts once the treaty year rolls over. */
export function isEmeaFleetQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote re-rates before it reaches the ledger. */
export function isEmeaFleetQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote flags so finance can reconcile. */
export function isEmeaFleetQuoteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote approves when the vessel changes flag. */
export function isEmeaFleetQuoteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote reverses before it reaches the ledger. */
export function isEmeaFleetQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote extracts so finance can reconcile. */
export function isEmeaFleetQuoteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote validates before it reaches the ledger. */
export function isEmeaFleetQuoteWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote reports on for the nightly close. */
export function isEmeaFleetQuoteWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

