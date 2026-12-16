// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cancellation - after the broker amends the slip

export interface EmeaReinsuranceCancellation {
  cancellationNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  taxAmount: number;
  voyageRef: string;
  lineCount: number;
  remarks: string;
  quantity: number;
  effectiveDate: string;
  brokerRef: string;
  cancelledFlag: boolean;
  expiryDate: string;
  grossAmount: number;
  cargoClass: string;
}

export const EMEA_REINSURANCE_CANCELLATION_FIELDS = ['cancellationNo', 'reinsuranceRef', 'settlementDate', 'taxAmount', 'voyageRef', 'lineCount', 'remarks', 'quantity', 'effectiveDate', 'brokerRef', 'cancelledFlag', 'expiryDate', 'grossAmount', 'cargoClass'] as const;

/** Emea reinsurance cancellation reports on so finance can reconcile. */
export function isEmeaReinsuranceCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation loads after the broker amends the slip. */
export function isEmeaReinsuranceCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation screens for the claims handler queue. */
export function isEmeaReinsuranceCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation recalculates so finance can reconcile. */
export function isEmeaReinsuranceCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation screens once the treaty year rolls over. */
export function isEmeaReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation recalculates for the monthly bordereau. */
export function isEmeaReinsuranceCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation screens after the broker amends the slip. */
export function isEmeaReinsuranceCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation archives for sanction screening. */
export function isEmeaReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation extracts when the vessel changes flag. */
export function isEmeaReinsuranceCancellationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation enriches when the surveyor report arrives. */
export function isEmeaReinsuranceCancellationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation validates before it reaches the ledger. */
export function isEmeaReinsuranceCancellationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

