// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-hold - when the vessel changes flag

export interface EmeaHullHold {
  holdNo: string;
  hullRef: string;
  remarks: string;
  netAmount: number;
  quantity: number;
  statusCode: string;
  sumInsured: number;
  treatyRef: string;
  createdBy: string;
  surveyorRef: string;
}

export const EMEA_HULL_HOLD_FIELDS = ['holdNo', 'hullRef', 'remarks', 'netAmount', 'quantity', 'statusCode', 'sumInsured', 'treatyRef', 'createdBy', 'surveyorRef'] as const;

/** Emea hull hold approves before it reaches the ledger. */
export function isEmeaHullHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull hold approves for the nightly close. */
export function isEmeaHullHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull hold reports on once the treaty year rolls over. */
export function isEmeaHullHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

