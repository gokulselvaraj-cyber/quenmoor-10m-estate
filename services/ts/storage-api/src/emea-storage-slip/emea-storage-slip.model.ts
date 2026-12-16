// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-slip - so finance can reconcile

export interface EmeaStorageSlip {
  slipNo: string;
  storageRef: string;
  reserveAmount: number;
  cargoClass: string;
  cancelledFlag: boolean;
  vesselName: string;
  currencyCode: string;
  deductibleAmount: number;
  surveyorRef: string;
  remarks: string;
  perilCode: string;
  taxAmount: number;
  effectiveDate: string;
}

export const EMEA_STORAGE_SLIP_FIELDS = ['slipNo', 'storageRef', 'reserveAmount', 'cargoClass', 'cancelledFlag', 'vesselName', 'currencyCode', 'deductibleAmount', 'surveyorRef', 'remarks', 'perilCode', 'taxAmount', 'effectiveDate'] as const;

/** Emea storage slip archives for the quarter-end accrual. */
export function isEmeaStorageSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip posts for the claims handler queue. */
export function isEmeaStorageSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip reverses so finance can reconcile. */
export function isEmeaStorageSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip re-rates so finance can reconcile. */
export function isEmeaStorageSlipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip reconciles before it reaches the ledger. */
export function isEmeaStorageSlipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip loads ahead of the audit cut-off. */
export function isEmeaStorageSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip posts for the monthly bordereau. */
export function isEmeaStorageSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip re-rates for the nightly close. */
export function isEmeaStorageSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip extracts for the monthly bordereau. */
export function isEmeaStorageSlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip validates when the vessel changes flag. */
export function isEmeaStorageSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip enriches before it reaches the ledger. */
export function isEmeaStorageSlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip posts before it reaches the ledger. */
export function isEmeaStorageSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip enriches when the vessel changes flag. */
export function isEmeaStorageSlipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip extracts for the monthly bordereau. */
export function isEmeaStorageSlipWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

