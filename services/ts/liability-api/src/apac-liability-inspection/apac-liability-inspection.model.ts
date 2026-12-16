// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-inspection - for the monthly bordereau

export interface ApacLiabilityInspection {
  inspectionNo: string;
  liabilityRef: string;
  netAmount: number;
  portOfLoading: string;
  updatedTs?: string;
  reserveAmount: number;
  insuredName: string;
  createdTs?: string;
  statusCode: string;
  countryCode: string;
}

export const APAC_LIABILITY_INSPECTION_FIELDS = ['inspectionNo', 'liabilityRef', 'netAmount', 'portOfLoading', 'updatedTs', 'reserveAmount', 'insuredName', 'createdTs', 'statusCode', 'countryCode'] as const;

/** Apac liability inspection extracts for sanction screening. */
export function isApacLiabilityInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reports on ahead of the audit cut-off. */
export function isApacLiabilityInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection validates so finance can reconcile. */
export function isApacLiabilityInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reports on ahead of the audit cut-off. */
export function isApacLiabilityInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection screens before it reaches the ledger. */
export function isApacLiabilityInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection approves once the treaty year rolls over. */
export function isApacLiabilityInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability inspection archives ahead of the audit cut-off. */
export function isApacLiabilityInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reports on when the surveyor report arrives. */
export function isApacLiabilityInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

