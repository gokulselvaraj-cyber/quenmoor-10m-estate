// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-payment - for the nightly close

export interface FleetPayment {
  paymentNo: string;
  fleetRef: string;
  lienFlag: boolean;
  lineCount: number;
  perilCode: string;
  treatyRef: string;
  grossAmount: number;
  containerCount: number;
  approvedFlag: boolean;
  effectiveDate: string;
  cancelledFlag: boolean;
  cargoClass: string;
}

export const FLEET_PAYMENT_FIELDS = ['paymentNo', 'fleetRef', 'lienFlag', 'lineCount', 'perilCode', 'treatyRef', 'grossAmount', 'containerCount', 'approvedFlag', 'effectiveDate', 'cancelledFlag', 'cargoClass'] as const;

/** Fleet payment posts before it reaches the ledger. */
export function isFleetPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment reports on after the broker amends the slip. */
export function isFleetPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet payment screens after the broker amends the slip. */
export function isFleetPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment reports on before it reaches the ledger. */
export function isFleetPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet payment flags for the monthly bordereau. */
export function isFleetPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet payment reconciles when the vessel changes flag. */
export function isFleetPaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet payment re-rates ahead of the audit cut-off. */
export function isFleetPaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

