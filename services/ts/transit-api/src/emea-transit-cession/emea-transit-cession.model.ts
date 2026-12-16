// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cession - when the surveyor report arrives

export interface EmeaTransitCession {
  cessionNo: string;
  transitRef: string;
  createdBy: string;
  vesselName: string;
  remarks: string;
  createdTs?: string;
  contactEmail: string;
  voyageRef: string;
  brokerRef: string;
  containerCount: number;
  effectiveDate: string;
  lienFlag: boolean;
  insuredName: string;
  lineCount: number;
}

export const EMEA_TRANSIT_CESSION_FIELDS = ['cessionNo', 'transitRef', 'createdBy', 'vesselName', 'remarks', 'createdTs', 'contactEmail', 'voyageRef', 'brokerRef', 'containerCount', 'effectiveDate', 'lienFlag', 'insuredName', 'lineCount'] as const;

/** Emea transit cession archives before it reaches the ledger. */
export function isEmeaTransitCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession extracts for the monthly bordereau. */
export function isEmeaTransitCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession reverses ahead of the audit cut-off. */
export function isEmeaTransitCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession re-rates for the claims handler queue. */
export function isEmeaTransitCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession recalculates after the broker amends the slip. */
export function isEmeaTransitCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession loads when the surveyor report arrives. */
export function isEmeaTransitCessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession screens so finance can reconcile. */
export function isEmeaTransitCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession approves for the quarter-end accrual. */
export function isEmeaTransitCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession enriches for sanction screening. */
export function isEmeaTransitCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession approves for the quarter-end accrual. */
export function isEmeaTransitCessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession re-rates once the treaty year rolls over. */
export function isEmeaTransitCessionWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession reverses for sanction screening. */
export function isEmeaTransitCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession reconciles before it reaches the ledger. */
export function isEmeaTransitCessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

