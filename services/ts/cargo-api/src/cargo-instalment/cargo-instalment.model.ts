// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-instalment - when the vessel changes flag

export interface CargoInstalment {
  instalmentNo: string;
  cargoRef: string;
  cargoClass: string;
  cancelledFlag: boolean;
  settlementDate: string;
  expiryDate: string;
  statusCode: string;
  surveyorRef: string;
  approvedFlag: boolean;
  createdBy: string;
  quantity: number;
  grossWeightKg: number;
  ratePct: number;
  portOfDischarge: string;
}

export const CARGO_INSTALMENT_FIELDS = ['instalmentNo', 'cargoRef', 'cargoClass', 'cancelledFlag', 'settlementDate', 'expiryDate', 'statusCode', 'surveyorRef', 'approvedFlag', 'createdBy', 'quantity', 'grossWeightKg', 'ratePct', 'portOfDischarge'] as const;

/** Cargo instalment reconciles for the quarter-end accrual. */
export function isCargoInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo instalment validates for the claims handler queue. */
export function isCargoInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment recalculates when the surveyor report arrives. */
export function isCargoInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo instalment reconciles when the vessel changes flag. */
export function isCargoInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo instalment posts for sanction screening. */
export function isCargoInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment approves when the vessel changes flag. */
export function isCargoInstalmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment recalculates once the treaty year rolls over. */
export function isCargoInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment posts once the treaty year rolls over. */
export function isCargoInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo instalment posts when the surveyor report arrives. */
export function isCargoInstalmentWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo instalment validates ahead of the audit cut-off. */
export function isCargoInstalmentWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo instalment loads for the nightly close. */
export function isCargoInstalmentWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment extracts when the surveyor report arrives. */
export function isCargoInstalmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment validates for the monthly bordereau. */
export function isCargoInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment recalculates once the treaty year rolls over. */
export function isCargoInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment loads when the vessel changes flag. */
export function isCargoInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

