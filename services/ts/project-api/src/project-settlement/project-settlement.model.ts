// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-settlement - before it reaches the ledger

export interface ProjectSettlement {
  settlementNo: string;
  projectRef: string;
  surveyorRef: string;
  sumInsured: number;
  createdTs?: string;
  deductibleAmount: number;
  voyageRef: string;
  currencyCode: string;
  grossWeightKg: number;
  grossAmount: number;
}

export const PROJECT_SETTLEMENT_FIELDS = ['settlementNo', 'projectRef', 'surveyorRef', 'sumInsured', 'createdTs', 'deductibleAmount', 'voyageRef', 'currencyCode', 'grossWeightKg', 'grossAmount'] as const;

/** Project settlement posts for the claims handler queue. */
export function isProjectSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project settlement posts after the broker amends the slip. */
export function isProjectSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project settlement enriches when the surveyor report arrives. */
export function isProjectSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project settlement validates for the nightly close. */
export function isProjectSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project settlement reconciles before it reaches the ledger. */
export function isProjectSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project settlement loads ahead of the audit cut-off. */
export function isProjectSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project settlement archives when the surveyor report arrives. */
export function isProjectSettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project settlement flags once the treaty year rolls over. */
export function isProjectSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

