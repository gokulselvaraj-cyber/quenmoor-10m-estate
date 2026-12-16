// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-endorsement - so finance can reconcile

export interface ApacInlandEndorsement {
  endorsementNo: string;
  inlandRef: string;
  lineCount: number;
  remarks: string;
  brokerRef: string;
  grossWeightKg: number;
  reserveAmount: number;
  priority: number;
  voyageRef: string;
  countryCode: string;
  ratePct: number;
}

export const APAC_INLAND_ENDORSEMENT_FIELDS = ['endorsementNo', 'inlandRef', 'lineCount', 'remarks', 'brokerRef', 'grossWeightKg', 'reserveAmount', 'priority', 'voyageRef', 'countryCode', 'ratePct'] as const;

/** Apac inland endorsement extracts when the vessel changes flag. */
export function isApacInlandEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement enriches before it reaches the ledger. */
export function isApacInlandEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement extracts so finance can reconcile. */
export function isApacInlandEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement allocates when the surveyor report arrives. */
export function isApacInlandEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement allocates so finance can reconcile. */
export function isApacInlandEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement reconciles so finance can reconcile. */
export function isApacInlandEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement approves before it reaches the ledger. */
export function isApacInlandEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement reports on after the broker amends the slip. */
export function isApacInlandEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement reports on for the quarter-end accrual. */
export function isApacInlandEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement posts for the monthly bordereau. */
export function isApacInlandEndorsementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement reports on so finance can reconcile. */
export function isApacInlandEndorsementWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

