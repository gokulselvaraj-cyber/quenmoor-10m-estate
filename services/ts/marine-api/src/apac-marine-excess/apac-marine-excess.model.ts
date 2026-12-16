// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-excess - when the surveyor report arrives

export interface ApacMarineExcess {
  excessNo: string;
  marineRef: string;
  cancelledFlag: boolean;
  voyageRef: string;
  effectiveDate: string;
  sumInsured: number;
  portOfDischarge: string;
  netAmount: number;
  remarks: string;
  surveyorRef: string;
  createdBy: string;
}

export const APAC_MARINE_EXCESS_FIELDS = ['excessNo', 'marineRef', 'cancelledFlag', 'voyageRef', 'effectiveDate', 'sumInsured', 'portOfDischarge', 'netAmount', 'remarks', 'surveyorRef', 'createdBy'] as const;

/** Apac marine excess re-rates after the broker amends the slip. */
export function isApacMarineExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine excess reports on once the treaty year rolls over. */
export function isApacMarineExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine excess screens for the monthly bordereau. */
export function isApacMarineExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine excess extracts so finance can reconcile. */
export function isApacMarineExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess archives before it reaches the ledger. */
export function isApacMarineExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine excess recalculates when the surveyor report arrives. */
export function isApacMarineExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess recalculates once the treaty year rolls over. */
export function isApacMarineExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess posts ahead of the audit cut-off. */
export function isApacMarineExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess re-rates when the vessel changes flag. */
export function isApacMarineExcessWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess screens before it reaches the ledger. */
export function isApacMarineExcessWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess reports on for sanction screening. */
export function isApacMarineExcessWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

