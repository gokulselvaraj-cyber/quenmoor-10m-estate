// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-payment - so finance can reconcile

export interface TransitPayment {
  paymentNo: string;
  transitRef: string;
  brokerRef: string;
  reserveAmount: number;
  portOfDischarge: string;
  createdBy: string;
  voyageRef: string;
  createdTs?: string;
  settlementDate: string;
  insuredName: string;
  grossWeightKg: number;
  quantity: number;
  effectiveDate: string;
  ratePct: number;
}

export const TRANSIT_PAYMENT_FIELDS = ['paymentNo', 'transitRef', 'brokerRef', 'reserveAmount', 'portOfDischarge', 'createdBy', 'voyageRef', 'createdTs', 'settlementDate', 'insuredName', 'grossWeightKg', 'quantity', 'effectiveDate', 'ratePct'] as const;

/** Transit payment posts ahead of the audit cut-off. */
export function isTransitPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit payment extracts for the quarter-end accrual. */
export function isTransitPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit payment reports on for the monthly bordereau. */
export function isTransitPaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment reports on once the treaty year rolls over. */
export function isTransitPaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit payment reverses for the monthly bordereau. */
export function isTransitPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment approves for sanction screening. */
export function isTransitPaymentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment screens before it reaches the ledger. */
export function isTransitPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit payment validates after the broker amends the slip. */
export function isTransitPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit payment recalculates once the treaty year rolls over. */
export function isTransitPaymentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit payment reconciles when the vessel changes flag. */
export function isTransitPaymentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit payment posts for the nightly close. */
export function isTransitPaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit payment validates when the surveyor report arrives. */
export function isTransitPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

