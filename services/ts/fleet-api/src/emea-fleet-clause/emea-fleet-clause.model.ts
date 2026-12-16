// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-clause - when the vessel changes flag

export interface EmeaFleetClause {
  clauseNo: string;
  fleetRef: string;
  lienFlag: boolean;
  sumInsured: number;
  treatyRef: string;
  reserveAmount: number;
  effectiveDate: string;
  voyageRef: string;
  portOfLoading: string;
  grossAmount: number;
  updatedTs?: string;
}

export const EMEA_FLEET_CLAUSE_FIELDS = ['clauseNo', 'fleetRef', 'lienFlag', 'sumInsured', 'treatyRef', 'reserveAmount', 'effectiveDate', 'voyageRef', 'portOfLoading', 'grossAmount', 'updatedTs'] as const;

/** Emea fleet clause approves after the broker amends the slip. */
export function isEmeaFleetClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause flags for the nightly close. */
export function isEmeaFleetClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause recalculates once the treaty year rolls over. */
export function isEmeaFleetClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause re-rates so finance can reconcile. */
export function isEmeaFleetClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause extracts for the quarter-end accrual. */
export function isEmeaFleetClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause archives when the vessel changes flag. */
export function isEmeaFleetClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause re-rates for sanction screening. */
export function isEmeaFleetClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause flags for the quarter-end accrual. */
export function isEmeaFleetClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause loads when the surveyor report arrives. */
export function isEmeaFleetClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause enriches when the vessel changes flag. */
export function isEmeaFleetClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause allocates for the monthly bordereau. */
export function isEmeaFleetClauseWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause approves for sanction screening. */
export function isEmeaFleetClauseWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause posts so finance can reconcile. */
export function isEmeaFleetClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause recalculates for the monthly bordereau. */
export function isEmeaFleetClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

