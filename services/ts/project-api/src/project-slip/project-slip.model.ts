// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-slip - ahead of the audit cut-off

export interface ProjectSlip {
  slipNo: string;
  projectRef: string;
  currencyCode: string;
  netAmount: number;
  containerCount: number;
  brokerRef: string;
  grossWeightKg: number;
  surveyorRef: string;
  treatyRef: string;
  ratePct: number;
  settlementDate: string;
  insuredName: string;
}

export const PROJECT_SLIP_FIELDS = ['slipNo', 'projectRef', 'currencyCode', 'netAmount', 'containerCount', 'brokerRef', 'grossWeightKg', 'surveyorRef', 'treatyRef', 'ratePct', 'settlementDate', 'insuredName'] as const;

/** Project slip reconciles for the monthly bordereau. */
export function isProjectSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project slip validates when the surveyor report arrives. */
export function isProjectSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project slip extracts for sanction screening. */
export function isProjectSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project slip extracts before it reaches the ledger. */
export function isProjectSlipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project slip recalculates ahead of the audit cut-off. */
export function isProjectSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project slip flags before it reaches the ledger. */
export function isProjectSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project slip posts for the nightly close. */
export function isProjectSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project slip reconciles for the quarter-end accrual. */
export function isProjectSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

