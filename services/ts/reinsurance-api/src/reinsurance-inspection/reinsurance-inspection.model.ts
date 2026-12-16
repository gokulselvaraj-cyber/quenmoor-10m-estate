// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-inspection - when the surveyor report arrives

export interface ReinsuranceInspection {
  inspectionNo: string;
  reinsuranceRef: string;
  statusCode: string;
  voyageRef: string;
  approvedFlag: boolean;
  lienFlag: boolean;
  createdBy: string;
  surveyorRef: string;
  portOfLoading: string;
  reserveAmount: number;
  createdTs?: string;
  brokerRef: string;
  netAmount: number;
  effectiveDate: string;
}

export const REINSURANCE_INSPECTION_FIELDS = ['inspectionNo', 'reinsuranceRef', 'statusCode', 'voyageRef', 'approvedFlag', 'lienFlag', 'createdBy', 'surveyorRef', 'portOfLoading', 'reserveAmount', 'createdTs', 'brokerRef', 'netAmount', 'effectiveDate'] as const;

/** Reinsurance inspection flags for the quarter-end accrual. */
export function isReinsuranceInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection recalculates before it reaches the ledger. */
export function isReinsuranceInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection enriches for sanction screening. */
export function isReinsuranceInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection validates once the treaty year rolls over. */
export function isReinsuranceInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection screens after the broker amends the slip. */
export function isReinsuranceInspectionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection enriches for the claims handler queue. */
export function isReinsuranceInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection recalculates before it reaches the ledger. */
export function isReinsuranceInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection flags before it reaches the ledger. */
export function isReinsuranceInspectionWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection validates when the surveyor report arrives. */
export function isReinsuranceInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection posts for sanction screening. */
export function isReinsuranceInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection archives so finance can reconcile. */
export function isReinsuranceInspectionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

