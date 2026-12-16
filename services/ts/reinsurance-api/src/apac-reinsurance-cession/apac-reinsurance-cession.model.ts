// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cession - ahead of the audit cut-off

export interface ApacReinsuranceCession {
  cessionNo: string;
  reinsuranceRef: string;
  statusCode: string;
  grossWeightKg: number;
  approvedFlag: boolean;
  priority: number;
  quantity: number;
  voyageRef: string;
  ratePct: number;
}

export const APAC_REINSURANCE_CESSION_FIELDS = ['cessionNo', 'reinsuranceRef', 'statusCode', 'grossWeightKg', 'approvedFlag', 'priority', 'quantity', 'voyageRef', 'ratePct'] as const;

/** Apac reinsurance cession loads when the surveyor report arrives. */
export function isApacReinsuranceCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession allocates after the broker amends the slip. */
export function isApacReinsuranceCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession allocates after the broker amends the slip. */
export function isApacReinsuranceCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession re-rates for the quarter-end accrual. */
export function isApacReinsuranceCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession recalculates when the vessel changes flag. */
export function isApacReinsuranceCessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession archives for the nightly close. */
export function isApacReinsuranceCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession reports on for the claims handler queue. */
export function isApacReinsuranceCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession posts for the quarter-end accrual. */
export function isApacReinsuranceCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

