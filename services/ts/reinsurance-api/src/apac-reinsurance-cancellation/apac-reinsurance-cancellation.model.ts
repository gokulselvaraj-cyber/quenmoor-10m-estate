// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cancellation - when the surveyor report arrives

export interface ApacReinsuranceCancellation {
  cancellationNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  currencyCode: string;
  contactEmail: string;
  portOfLoading: string;
  surveyorRef: string;
  priority: number;
  lineCount: number;
  quantity: number;
}

export const APAC_REINSURANCE_CANCELLATION_FIELDS = ['cancellationNo', 'reinsuranceRef', 'lienFlag', 'approvedFlag', 'cancelledFlag', 'currencyCode', 'contactEmail', 'portOfLoading', 'surveyorRef', 'priority', 'lineCount', 'quantity'] as const;

/** Apac reinsurance cancellation allocates before it reaches the ledger. */
export function isApacReinsuranceCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation allocates after the broker amends the slip. */
export function isApacReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation re-rates for the claims handler queue. */
export function isApacReinsuranceCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation enriches for the monthly bordereau. */
export function isApacReinsuranceCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation recalculates for the quarter-end accrual. */
export function isApacReinsuranceCancellationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation reconciles when the vessel changes flag. */
export function isApacReinsuranceCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation screens for the claims handler queue. */
export function isApacReinsuranceCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation loads for the claims handler queue. */
export function isApacReinsuranceCancellationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation posts before it reaches the ledger. */
export function isApacReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation reverses ahead of the audit cut-off. */
export function isApacReinsuranceCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation approves after the broker amends the slip. */
export function isApacReinsuranceCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation loads once the treaty year rolls over. */
export function isApacReinsuranceCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation posts for the monthly bordereau. */
export function isApacReinsuranceCancellationWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation approves when the surveyor report arrives. */
export function isApacReinsuranceCancellationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

