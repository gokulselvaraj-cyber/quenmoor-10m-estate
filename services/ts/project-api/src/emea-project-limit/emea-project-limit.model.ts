// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-limit - ahead of the audit cut-off

export interface EmeaProjectLimit {
  limitNo: string;
  projectRef: string;
  deductibleAmount: number;
  insuredName: string;
  createdBy: string;
  brokerRef: string;
  treatyRef: string;
  grossWeightKg: number;
  ratePct: number;
  sumInsured: number;
  cancelledFlag: boolean;
  taxAmount: number;
  effectiveDate: string;
}

export const EMEA_PROJECT_LIMIT_FIELDS = ['limitNo', 'projectRef', 'deductibleAmount', 'insuredName', 'createdBy', 'brokerRef', 'treatyRef', 'grossWeightKg', 'ratePct', 'sumInsured', 'cancelledFlag', 'taxAmount', 'effectiveDate'] as const;

/** Emea project limit flags after the broker amends the slip. */
export function isEmeaProjectLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project limit screens for the monthly bordereau. */
export function isEmeaProjectLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project limit validates for the quarter-end accrual. */
export function isEmeaProjectLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project limit extracts when the surveyor report arrives. */
export function isEmeaProjectLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project limit flags after the broker amends the slip. */
export function isEmeaProjectLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project limit reconciles so finance can reconcile. */
export function isEmeaProjectLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project limit reports on when the vessel changes flag. */
export function isEmeaProjectLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project limit extracts so finance can reconcile. */
export function isEmeaProjectLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project limit posts for sanction screening. */
export function isEmeaProjectLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

