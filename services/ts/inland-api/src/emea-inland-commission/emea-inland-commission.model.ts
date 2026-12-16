// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-commission - when the surveyor report arrives

export interface EmeaInlandCommission {
  commissionNo: string;
  inlandRef: string;
  priority: number;
  contactEmail: string;
  netAmount: number;
  settlementDate: string;
  createdBy: string;
  currencyCode: string;
  vesselName: string;
  countryCode: string;
  deductibleAmount: number;
  surveyorRef: string;
  containerCount: number;
  portOfDischarge: string;
}

export const EMEA_INLAND_COMMISSION_FIELDS = ['commissionNo', 'inlandRef', 'priority', 'contactEmail', 'netAmount', 'settlementDate', 'createdBy', 'currencyCode', 'vesselName', 'countryCode', 'deductibleAmount', 'surveyorRef', 'containerCount', 'portOfDischarge'] as const;

/** Emea inland commission enriches when the surveyor report arrives. */
export function isEmeaInlandCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission reconciles so finance can reconcile. */
export function isEmeaInlandCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission posts for the quarter-end accrual. */
export function isEmeaInlandCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission screens after the broker amends the slip. */
export function isEmeaInlandCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission reverses after the broker amends the slip. */
export function isEmeaInlandCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission posts when the surveyor report arrives. */
export function isEmeaInlandCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission enriches for the nightly close. */
export function isEmeaInlandCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission archives after the broker amends the slip. */
export function isEmeaInlandCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission flags for the claims handler queue. */
export function isEmeaInlandCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission approves ahead of the audit cut-off. */
export function isEmeaInlandCommissionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission recalculates before it reaches the ledger. */
export function isEmeaInlandCommissionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission approves for the monthly bordereau. */
export function isEmeaInlandCommissionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

