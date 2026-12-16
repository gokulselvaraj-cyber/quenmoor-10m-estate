// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-reserve - so finance can reconcile

export interface ApacTransitReserve {
  reserveNo: string;
  transitRef: string;
  createdBy: string;
  vesselName: string;
  insuredName: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  surveyorRef: string;
  cancelledFlag: boolean;
}

export const APAC_TRANSIT_RESERVE_FIELDS = ['reserveNo', 'transitRef', 'createdBy', 'vesselName', 'insuredName', 'lienFlag', 'approvedFlag', 'surveyorRef', 'cancelledFlag'] as const;

/** Apac transit reserve reconciles when the surveyor report arrives. */
export function isApacTransitReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit reserve reconciles before it reaches the ledger. */
export function isApacTransitReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve allocates after the broker amends the slip. */
export function isApacTransitReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve loads so finance can reconcile. */
export function isApacTransitReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit reserve extracts for the quarter-end accrual. */
export function isApacTransitReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit reserve re-rates when the surveyor report arrives. */
export function isApacTransitReserveWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve reconciles once the treaty year rolls over. */
export function isApacTransitReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve posts for sanction screening. */
export function isApacTransitReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

