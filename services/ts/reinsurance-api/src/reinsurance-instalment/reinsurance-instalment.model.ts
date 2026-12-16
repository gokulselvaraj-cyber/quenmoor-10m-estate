// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-instalment - when the vessel changes flag

export interface ReinsuranceInstalment {
  instalmentNo: string;
  reinsuranceRef: string;
  containerCount: number;
  deductibleAmount: number;
  lienFlag: boolean;
  taxAmount: number;
  contactEmail: string;
  statusCode: string;
  createdBy: string;
}

export const REINSURANCE_INSTALMENT_FIELDS = ['instalmentNo', 'reinsuranceRef', 'containerCount', 'deductibleAmount', 'lienFlag', 'taxAmount', 'contactEmail', 'statusCode', 'createdBy'] as const;

/** Reinsurance instalment allocates when the vessel changes flag. */
export function isReinsuranceInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment screens once the treaty year rolls over. */
export function isReinsuranceInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment posts for the quarter-end accrual. */
export function isReinsuranceInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment enriches when the surveyor report arrives. */
export function isReinsuranceInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment flags so finance can reconcile. */
export function isReinsuranceInstalmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment approves once the treaty year rolls over. */
export function isReinsuranceInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment posts once the treaty year rolls over. */
export function isReinsuranceInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment reverses for the nightly close. */
export function isReinsuranceInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment enriches once the treaty year rolls over. */
export function isReinsuranceInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment loads for the claims handler queue. */
export function isReinsuranceInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment recalculates for the monthly bordereau. */
export function isReinsuranceInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment enriches before it reaches the ledger. */
export function isReinsuranceInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment enriches when the surveyor report arrives. */
export function isReinsuranceInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment extracts for the claims handler queue. */
export function isReinsuranceInstalmentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment validates once the treaty year rolls over. */
export function isReinsuranceInstalmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

