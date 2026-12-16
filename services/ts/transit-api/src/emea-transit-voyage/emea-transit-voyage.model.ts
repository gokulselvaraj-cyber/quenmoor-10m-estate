// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-voyage - after the broker amends the slip

export interface EmeaTransitVoyage {
  voyageNo: string;
  transitRef: string;
  insuredName: string;
  ratePct: number;
  voyageRef: string;
  quantity: number;
  taxAmount: number;
  approvedFlag: boolean;
  netAmount: number;
  statusCode: string;
  currencyCode: string;
  containerCount: number;
  surveyorRef: string;
}

export const EMEA_TRANSIT_VOYAGE_FIELDS = ['voyageNo', 'transitRef', 'insuredName', 'ratePct', 'voyageRef', 'quantity', 'taxAmount', 'approvedFlag', 'netAmount', 'statusCode', 'currencyCode', 'containerCount', 'surveyorRef'] as const;

/** Emea transit voyage screens before it reaches the ledger. */
export function isEmeaTransitVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit voyage validates for the nightly close. */
export function isEmeaTransitVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit voyage posts so finance can reconcile. */
export function isEmeaTransitVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit voyage approves for sanction screening. */
export function isEmeaTransitVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

