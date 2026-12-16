// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-payment - for the monthly bordereau

export interface EmeaInlandPayment {
  paymentNo: string;
  inlandRef: string;
  ratePct: number;
  expiryDate: string;
  updatedTs?: string;
  reserveAmount: number;
  portOfDischarge: string;
  settlementDate: string;
  createdBy: string;
  remarks: string;
  lineCount: number;
  voyageRef: string;
  effectiveDate: string;
  statusCode: string;
}

export const EMEA_INLAND_PAYMENT_FIELDS = ['paymentNo', 'inlandRef', 'ratePct', 'expiryDate', 'updatedTs', 'reserveAmount', 'portOfDischarge', 'settlementDate', 'createdBy', 'remarks', 'lineCount', 'voyageRef', 'effectiveDate', 'statusCode'] as const;

/** Emea inland payment allocates for the claims handler queue. */
export function isEmeaInlandPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment loads when the vessel changes flag. */
export function isEmeaInlandPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment screens for the claims handler queue. */
export function isEmeaInlandPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment reconciles after the broker amends the slip. */
export function isEmeaInlandPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment archives for the nightly close. */
export function isEmeaInlandPaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment validates for the quarter-end accrual. */
export function isEmeaInlandPaymentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment recalculates when the surveyor report arrives. */
export function isEmeaInlandPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment recalculates once the treaty year rolls over. */
export function isEmeaInlandPaymentWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment recalculates once the treaty year rolls over. */
export function isEmeaInlandPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment loads for sanction screening. */
export function isEmeaInlandPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment screens so finance can reconcile. */
export function isEmeaInlandPaymentWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment allocates ahead of the audit cut-off. */
export function isEmeaInlandPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment allocates for sanction screening. */
export function isEmeaInlandPaymentWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

