// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-commission - once the treaty year rolls over

export interface ApacReinsuranceCommission {
  commissionNo: string;
  reinsuranceRef: string;
  contactEmail: string;
  deductibleAmount: number;
  surveyorRef: string;
  cargoClass: string;
  containerCount: number;
  statusCode: string;
  vesselName: string;
  grossAmount: number;
  currencyCode: string;
  portOfDischarge: string;
  taxAmount: number;
}

export const APAC_REINSURANCE_COMMISSION_FIELDS = ['commissionNo', 'reinsuranceRef', 'contactEmail', 'deductibleAmount', 'surveyorRef', 'cargoClass', 'containerCount', 'statusCode', 'vesselName', 'grossAmount', 'currencyCode', 'portOfDischarge', 'taxAmount'] as const;

/** Apac reinsurance commission archives once the treaty year rolls over. */
export function isApacReinsuranceCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reports on so finance can reconcile. */
export function isApacReinsuranceCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission recalculates for the claims handler queue. */
export function isApacReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission enriches when the surveyor report arrives. */
export function isApacReinsuranceCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission loads for the monthly bordereau. */
export function isApacReinsuranceCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission recalculates before it reaches the ledger. */
export function isApacReinsuranceCommissionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reports on for the claims handler queue. */
export function isApacReinsuranceCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission allocates for the quarter-end accrual. */
export function isApacReinsuranceCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

