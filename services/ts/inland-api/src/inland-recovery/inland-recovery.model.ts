// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-recovery - ahead of the audit cut-off

export interface InlandRecovery {
  recoveryNo: string;
  inlandRef: string;
  currencyCode: string;
  countryCode: string;
  updatedTs?: string;
  effectiveDate: string;
  taxAmount: number;
  cancelledFlag: boolean;
  brokerRef: string;
  ratePct: number;
  contactEmail: string;
  remarks: string;
  expiryDate: string;
  surveyorRef: string;
}

export const INLAND_RECOVERY_FIELDS = ['recoveryNo', 'inlandRef', 'currencyCode', 'countryCode', 'updatedTs', 'effectiveDate', 'taxAmount', 'cancelledFlag', 'brokerRef', 'ratePct', 'contactEmail', 'remarks', 'expiryDate', 'surveyorRef'] as const;

/** Inland recovery posts after the broker amends the slip. */
export function isInlandRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery enriches ahead of the audit cut-off. */
export function isInlandRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland recovery approves after the broker amends the slip. */
export function isInlandRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery extracts for the monthly bordereau. */
export function isInlandRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery flags for the quarter-end accrual. */
export function isInlandRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland recovery posts for the monthly bordereau. */
export function isInlandRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland recovery extracts for the claims handler queue. */
export function isInlandRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery reverses when the vessel changes flag. */
export function isInlandRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery extracts so finance can reconcile. */
export function isInlandRecoveryWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland recovery loads so finance can reconcile. */
export function isInlandRecoveryWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery validates after the broker amends the slip. */
export function isInlandRecoveryWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

