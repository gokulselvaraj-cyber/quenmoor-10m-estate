// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-container - for the quarter-end accrual

export interface ApacOffshoreContainer {
  containerNo: string;
  offshoreRef: string;
  ratePct: number;
  approvedFlag: boolean;
  grossWeightKg: number;
  contactEmail: string;
  netAmount: number;
  sumInsured: number;
  insuredName: string;
  createdTs?: string;
  effectiveDate: string;
  countryCode: string;
  priority: number;
}

export const APAC_OFFSHORE_CONTAINER_FIELDS = ['containerNo', 'offshoreRef', 'ratePct', 'approvedFlag', 'grossWeightKg', 'contactEmail', 'netAmount', 'sumInsured', 'insuredName', 'createdTs', 'effectiveDate', 'countryCode', 'priority'] as const;

/** Apac offshore container flags for the monthly bordereau. */
export function isApacOffshoreContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container archives ahead of the audit cut-off. */
export function isApacOffshoreContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container recalculates when the vessel changes flag. */
export function isApacOffshoreContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container flags for the quarter-end accrual. */
export function isApacOffshoreContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container recalculates when the vessel changes flag. */
export function isApacOffshoreContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore container re-rates for sanction screening. */
export function isApacOffshoreContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container extracts for the nightly close. */
export function isApacOffshoreContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

