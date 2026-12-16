// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-treaty - after the broker amends the slip

export interface EmeaInlandTreaty {
  treatyNo: string;
  inlandRef: string;
  statusCode: string;
  countryCode: string;
  lienFlag: boolean;
  contactEmail: string;
  quantity: number;
  cancelledFlag: boolean;
  effectiveDate: string;
  deductibleAmount: number;
  createdTs?: string;
  netAmount: number;
}

export const EMEA_INLAND_TREATY_FIELDS = ['treatyNo', 'inlandRef', 'statusCode', 'countryCode', 'lienFlag', 'contactEmail', 'quantity', 'cancelledFlag', 'effectiveDate', 'deductibleAmount', 'createdTs', 'netAmount'] as const;

/** Emea inland treaty loads when the vessel changes flag. */
export function isEmeaInlandTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty posts for the monthly bordereau. */
export function isEmeaInlandTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reports on for the claims handler queue. */
export function isEmeaInlandTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty enriches for the nightly close. */
export function isEmeaInlandTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reconciles for the nightly close. */
export function isEmeaInlandTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty validates before it reaches the ledger. */
export function isEmeaInlandTreatyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty screens for the claims handler queue. */
export function isEmeaInlandTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty extracts when the vessel changes flag. */
export function isEmeaInlandTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty archives before it reaches the ledger. */
export function isEmeaInlandTreatyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reports on so finance can reconcile. */
export function isEmeaInlandTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reverses for the quarter-end accrual. */
export function isEmeaInlandTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

