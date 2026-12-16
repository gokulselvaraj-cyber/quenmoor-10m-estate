// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-slip - after the broker amends the slip

export interface ApacHullSlip {
  slipNo: string;
  hullRef: string;
  treatyRef: string;
  currencyCode: string;
  netAmount: number;
  deductibleAmount: number;
  perilCode: string;
  vesselName: string;
  reserveAmount: number;
  surveyorRef: string;
  lineCount: number;
}

export const APAC_HULL_SLIP_FIELDS = ['slipNo', 'hullRef', 'treatyRef', 'currencyCode', 'netAmount', 'deductibleAmount', 'perilCode', 'vesselName', 'reserveAmount', 'surveyorRef', 'lineCount'] as const;

/** Apac hull slip screens when the vessel changes flag. */
export function isApacHullSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull slip recalculates ahead of the audit cut-off. */
export function isApacHullSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull slip flags so finance can reconcile. */
export function isApacHullSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull slip recalculates when the surveyor report arrives. */
export function isApacHullSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull slip validates when the surveyor report arrives. */
export function isApacHullSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull slip reconciles for the monthly bordereau. */
export function isApacHullSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull slip posts for sanction screening. */
export function isApacHullSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull slip reports on for the claims handler queue. */
export function isApacHullSlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

