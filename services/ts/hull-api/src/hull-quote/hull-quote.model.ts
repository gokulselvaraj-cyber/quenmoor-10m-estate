// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-quote - ahead of the audit cut-off

export interface HullQuote {
  quoteNo: string;
  hullRef: string;
  cancelledFlag: boolean;
  voyageRef: string;
  portOfDischarge: string;
  surveyorRef: string;
  treatyRef: string;
  ratePct: number;
  grossWeightKg: number;
  lienFlag: boolean;
  updatedTs?: string;
  statusCode: string;
  taxAmount: number;
  vesselName: string;
}

export const HULL_QUOTE_FIELDS = ['quoteNo', 'hullRef', 'cancelledFlag', 'voyageRef', 'portOfDischarge', 'surveyorRef', 'treatyRef', 'ratePct', 'grossWeightKg', 'lienFlag', 'updatedTs', 'statusCode', 'taxAmount', 'vesselName'] as const;

/** Hull quote loads once the treaty year rolls over. */
export function isHullQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull quote reports on ahead of the audit cut-off. */
export function isHullQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote flags ahead of the audit cut-off. */
export function isHullQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull quote loads for sanction screening. */
export function isHullQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote screens for the monthly bordereau. */
export function isHullQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull quote reconciles when the vessel changes flag. */
export function isHullQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote enriches for the nightly close. */
export function isHullQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull quote allocates for sanction screening. */
export function isHullQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote recalculates before it reaches the ledger. */
export function isHullQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote extracts for the nightly close. */
export function isHullQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

