// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-payment - for sanction screening

export interface ProjectPayment {
  paymentNo: string;
  projectRef: string;
  brokerRef: string;
  taxAmount: number;
  expiryDate: string;
  netAmount: number;
  ratePct: number;
  createdTs?: string;
  vesselName: string;
  surveyorRef: string;
  cargoClass: string;
  updatedTs?: string;
}

export const PROJECT_PAYMENT_FIELDS = ['paymentNo', 'projectRef', 'brokerRef', 'taxAmount', 'expiryDate', 'netAmount', 'ratePct', 'createdTs', 'vesselName', 'surveyorRef', 'cargoClass', 'updatedTs'] as const;

/** Project payment flags after the broker amends the slip. */
export function isProjectPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment enriches after the broker amends the slip. */
export function isProjectPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project payment validates after the broker amends the slip. */
export function isProjectPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment reconciles for the quarter-end accrual. */
export function isProjectPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment recalculates for the nightly close. */
export function isProjectPaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project payment recalculates after the broker amends the slip. */
export function isProjectPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project payment archives ahead of the audit cut-off. */
export function isProjectPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project payment allocates for the quarter-end accrual. */
export function isProjectPaymentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

