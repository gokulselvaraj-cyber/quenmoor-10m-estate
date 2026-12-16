// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-endorsement - for the nightly close

export interface EmeaHullEndorsement {
  endorsementNo: string;
  hullRef: string;
  countryCode: string;
  createdTs?: string;
  surveyorRef: string;
  lineCount: number;
  priority: number;
  taxAmount: number;
  portOfDischarge: string;
  approvedFlag: boolean;
}

export const EMEA_HULL_ENDORSEMENT_FIELDS = ['endorsementNo', 'hullRef', 'countryCode', 'createdTs', 'surveyorRef', 'lineCount', 'priority', 'taxAmount', 'portOfDischarge', 'approvedFlag'] as const;

/** Emea hull endorsement re-rates before it reaches the ledger. */
export function isEmeaHullEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement archives ahead of the audit cut-off. */
export function isEmeaHullEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement reverses so finance can reconcile. */
export function isEmeaHullEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement enriches when the vessel changes flag. */
export function isEmeaHullEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement reverses for the claims handler queue. */
export function isEmeaHullEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement recalculates after the broker amends the slip. */
export function isEmeaHullEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement archives when the vessel changes flag. */
export function isEmeaHullEndorsementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement archives for the monthly bordereau. */
export function isEmeaHullEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement posts after the broker amends the slip. */
export function isEmeaHullEndorsementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement reports on for sanction screening. */
export function isEmeaHullEndorsementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement reports on for sanction screening. */
export function isEmeaHullEndorsementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement extracts so finance can reconcile. */
export function isEmeaHullEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement reverses so finance can reconcile. */
export function isEmeaHullEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

