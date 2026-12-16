// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-inspection - before it reaches the ledger

export interface ApacCargoInspection {
  inspectionNo: string;
  cargoRef: string;
  ratePct: number;
  approvedFlag: boolean;
  surveyorRef: string;
  countryCode: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  brokerRef: string;
  settlementDate: string;
  remarks: string;
}

export const APAC_CARGO_INSPECTION_FIELDS = ['inspectionNo', 'cargoRef', 'ratePct', 'approvedFlag', 'surveyorRef', 'countryCode', 'reserveAmount', 'cancelledFlag', 'brokerRef', 'settlementDate', 'remarks'] as const;

/** Apac cargo inspection loads for the quarter-end accrual. */
export function isApacCargoInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection validates for sanction screening. */
export function isApacCargoInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection re-rates so finance can reconcile. */
export function isApacCargoInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection screens when the surveyor report arrives. */
export function isApacCargoInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection allocates when the surveyor report arrives. */
export function isApacCargoInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

