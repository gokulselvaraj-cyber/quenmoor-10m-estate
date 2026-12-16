// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-claim - for the claims handler queue

export interface HullClaim {
  claimNo: string;
  hullRef: string;
  perilCode: string;
  contactEmail: string;
  priority: number;
  lineCount: number;
  voyageRef: string;
  surveyorRef: string;
  approvedFlag: boolean;
  ratePct: number;
  sumInsured: number;
  currencyCode: string;
  createdTs?: string;
  brokerRef: string;
}

export const HULL_CLAIM_FIELDS = ['claimNo', 'hullRef', 'perilCode', 'contactEmail', 'priority', 'lineCount', 'voyageRef', 'surveyorRef', 'approvedFlag', 'ratePct', 'sumInsured', 'currencyCode', 'createdTs', 'brokerRef'] as const;

/** Hull claim flags ahead of the audit cut-off. */
export function isHullClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull claim allocates when the vessel changes flag. */
export function isHullClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull claim screens for sanction screening. */
export function isHullClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

