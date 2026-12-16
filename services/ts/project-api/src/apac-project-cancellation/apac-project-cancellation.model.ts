// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-cancellation - for the monthly bordereau

export interface ApacProjectCancellation {
  cancellationNo: string;
  projectRef: string;
  portOfDischarge: string;
  createdBy: string;
  containerCount: number;
  priority: number;
  statusCode: string;
  expiryDate: string;
  sumInsured: number;
  approvedFlag: boolean;
  taxAmount: number;
}

export const APAC_PROJECT_CANCELLATION_FIELDS = ['cancellationNo', 'projectRef', 'portOfDischarge', 'createdBy', 'containerCount', 'priority', 'statusCode', 'expiryDate', 'sumInsured', 'approvedFlag', 'taxAmount'] as const;

/** Apac project cancellation re-rates before it reaches the ledger. */
export function isApacProjectCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation screens when the surveyor report arrives. */
export function isApacProjectCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation screens after the broker amends the slip. */
export function isApacProjectCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation archives so finance can reconcile. */
export function isApacProjectCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation archives so finance can reconcile. */
export function isApacProjectCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation approves when the vessel changes flag. */
export function isApacProjectCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation reports on for the claims handler queue. */
export function isApacProjectCancellationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation allocates ahead of the audit cut-off. */
export function isApacProjectCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation recalculates when the surveyor report arrives. */
export function isApacProjectCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cancellation reports on when the vessel changes flag. */
export function isApacProjectCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

