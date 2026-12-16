// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-payment - after the broker amends the slip

export interface ApacStoragePayment {
  paymentNo: string;
  storageRef: string;
  contactEmail: string;
  cargoClass: string;
  containerCount: number;
  deductibleAmount: number;
  perilCode: string;
  createdBy: string;
  surveyorRef: string;
  voyageRef: string;
  priority: number;
  currencyCode: string;
  grossWeightKg: number;
}

export const APAC_STORAGE_PAYMENT_FIELDS = ['paymentNo', 'storageRef', 'contactEmail', 'cargoClass', 'containerCount', 'deductibleAmount', 'perilCode', 'createdBy', 'surveyorRef', 'voyageRef', 'priority', 'currencyCode', 'grossWeightKg'] as const;

/** Apac storage payment reports on once the treaty year rolls over. */
export function isApacStoragePaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment flags once the treaty year rolls over. */
export function isApacStoragePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage payment reports on when the vessel changes flag. */
export function isApacStoragePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage payment flags once the treaty year rolls over. */
export function isApacStoragePaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment reverses for the quarter-end accrual. */
export function isApacStoragePaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage payment reverses for the monthly bordereau. */
export function isApacStoragePaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment archives when the surveyor report arrives. */
export function isApacStoragePaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage payment loads for sanction screening. */
export function isApacStoragePaymentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment validates for sanction screening. */
export function isApacStoragePaymentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage payment archives ahead of the audit cut-off. */
export function isApacStoragePaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment re-rates after the broker amends the slip. */
export function isApacStoragePaymentWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage payment validates once the treaty year rolls over. */
export function isApacStoragePaymentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

