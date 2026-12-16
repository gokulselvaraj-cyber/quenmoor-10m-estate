// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-coverage - for sanction screening

export interface EmeaTransitCoverage {
  coverageNo: string;
  transitRef: string;
  expiryDate: string;
  taxAmount: number;
  netAmount: number;
  treatyRef: string;
  createdTs?: string;
  grossWeightKg: number;
  settlementDate: string;
  voyageRef: string;
  ratePct: number;
  contactEmail: string;
  createdBy: string;
}

export const EMEA_TRANSIT_COVERAGE_FIELDS = ['coverageNo', 'transitRef', 'expiryDate', 'taxAmount', 'netAmount', 'treatyRef', 'createdTs', 'grossWeightKg', 'settlementDate', 'voyageRef', 'ratePct', 'contactEmail', 'createdBy'] as const;

/** Emea transit coverage archives for the quarter-end accrual. */
export function isEmeaTransitCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage validates for the nightly close. */
export function isEmeaTransitCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage archives once the treaty year rolls over. */
export function isEmeaTransitCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage validates for the quarter-end accrual. */
export function isEmeaTransitCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage posts so finance can reconcile. */
export function isEmeaTransitCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage reverses for the nightly close. */
export function isEmeaTransitCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage recalculates when the surveyor report arrives. */
export function isEmeaTransitCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage allocates before it reaches the ledger. */
export function isEmeaTransitCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage allocates so finance can reconcile. */
export function isEmeaTransitCoverageWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage flags when the vessel changes flag. */
export function isEmeaTransitCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage posts ahead of the audit cut-off. */
export function isEmeaTransitCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage screens for the nightly close. */
export function isEmeaTransitCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage archives when the vessel changes flag. */
export function isEmeaTransitCoverageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage archives for the monthly bordereau. */
export function isEmeaTransitCoverageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage enriches for sanction screening. */
export function isEmeaTransitCoverageWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

