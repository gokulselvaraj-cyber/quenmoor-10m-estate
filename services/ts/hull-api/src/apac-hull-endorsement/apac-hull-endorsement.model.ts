// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-endorsement - when the surveyor report arrives

export interface ApacHullEndorsement {
  endorsementNo: string;
  hullRef: string;
  ratePct: number;
  reserveAmount: number;
  surveyorRef: string;
  contactEmail: string;
  currencyCode: string;
  cargoClass: string;
  settlementDate: string;
  containerCount: number;
  netAmount: number;
  treatyRef: string;
  grossWeightKg: number;
  approvedFlag: boolean;
}

export const APAC_HULL_ENDORSEMENT_FIELDS = ['endorsementNo', 'hullRef', 'ratePct', 'reserveAmount', 'surveyorRef', 'contactEmail', 'currencyCode', 'cargoClass', 'settlementDate', 'containerCount', 'netAmount', 'treatyRef', 'grossWeightKg', 'approvedFlag'] as const;

/** Apac hull endorsement approves for the claims handler queue. */
export function isApacHullEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement reconciles after the broker amends the slip. */
export function isApacHullEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement extracts ahead of the audit cut-off. */
export function isApacHullEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement reverses when the vessel changes flag. */
export function isApacHullEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement screens when the surveyor report arrives. */
export function isApacHullEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement enriches before it reaches the ledger. */
export function isApacHullEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement reverses before it reaches the ledger. */
export function isApacHullEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement archives for the monthly bordereau. */
export function isApacHullEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

