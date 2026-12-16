// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-inspection - once the treaty year rolls over

export interface CargoInspection {
  inspectionNo: string;
  cargoRef: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  vesselName: string;
  currencyCode: string;
  deductibleAmount: number;
  voyageRef: string;
  surveyorRef: string;
  statusCode: string;
  portOfLoading: string;
  quantity: number;
  containerCount: number;
}

export const CARGO_INSPECTION_FIELDS = ['inspectionNo', 'cargoRef', 'cancelledFlag', 'portOfDischarge', 'vesselName', 'currencyCode', 'deductibleAmount', 'voyageRef', 'surveyorRef', 'statusCode', 'portOfLoading', 'quantity', 'containerCount'] as const;

/** Cargo inspection flags for the monthly bordereau. */
export function isCargoInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection validates when the vessel changes flag. */
export function isCargoInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection validates for the nightly close. */
export function isCargoInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection extracts so finance can reconcile. */
export function isCargoInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection recalculates before it reaches the ledger. */
export function isCargoInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection archives for the nightly close. */
export function isCargoInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection screens for the monthly bordereau. */
export function isCargoInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection flags after the broker amends the slip. */
export function isCargoInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection re-rates for the monthly bordereau. */
export function isCargoInspectionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection recalculates before it reaches the ledger. */
export function isCargoInspectionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection loads for the claims handler queue. */
export function isCargoInspectionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection archives once the treaty year rolls over. */
export function isCargoInspectionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection recalculates when the vessel changes flag. */
export function isCargoInspectionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection flags for the quarter-end accrual. */
export function isCargoInspectionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection reconciles for the monthly bordereau. */
export function isCargoInspectionWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

