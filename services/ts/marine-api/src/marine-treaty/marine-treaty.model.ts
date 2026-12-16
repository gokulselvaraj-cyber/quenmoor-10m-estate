// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-treaty - after the broker amends the slip

export interface MarineTreaty {
  treatyNo: string;
  marineRef: string;
  remarks: string;
  priority: number;
  netAmount: number;
  sumInsured: number;
  createdTs?: string;
  voyageRef: string;
  settlementDate: string;
  updatedTs?: string;
  contactEmail: string;
  approvedFlag: boolean;
}

export const MARINE_TREATY_FIELDS = ['treatyNo', 'marineRef', 'remarks', 'priority', 'netAmount', 'sumInsured', 'createdTs', 'voyageRef', 'settlementDate', 'updatedTs', 'contactEmail', 'approvedFlag'] as const;

/** Marine treaty archives for the quarter-end accrual. */
export function isMarineTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine treaty enriches for the monthly bordereau. */
export function isMarineTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine treaty loads when the surveyor report arrives. */
export function isMarineTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine treaty recalculates when the vessel changes flag. */
export function isMarineTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine treaty screens for the nightly close. */
export function isMarineTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine treaty recalculates so finance can reconcile. */
export function isMarineTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine treaty screens for the claims handler queue. */
export function isMarineTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine treaty re-rates for sanction screening. */
export function isMarineTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

