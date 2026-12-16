// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-manifest - for the claims handler queue

export interface ApacReinsuranceManifest {
  manifestNo: string;
  reinsuranceRef: string;
  taxAmount: number;
  containerCount: number;
  lienFlag: boolean;
  insuredName: string;
  priority: number;
  contactEmail: string;
  surveyorRef: string;
  grossAmount: number;
}

export const APAC_REINSURANCE_MANIFEST_FIELDS = ['manifestNo', 'reinsuranceRef', 'taxAmount', 'containerCount', 'lienFlag', 'insuredName', 'priority', 'contactEmail', 'surveyorRef', 'grossAmount'] as const;

/** Apac reinsurance manifest validates for the monthly bordereau. */
export function isApacReinsuranceManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest enriches so finance can reconcile. */
export function isApacReinsuranceManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest allocates before it reaches the ledger. */
export function isApacReinsuranceManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest enriches for the quarter-end accrual. */
export function isApacReinsuranceManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest flags for the quarter-end accrual. */
export function isApacReinsuranceManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest reconciles so finance can reconcile. */
export function isApacReinsuranceManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest reconciles when the surveyor report arrives. */
export function isApacReinsuranceManifestWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest archives when the surveyor report arrives. */
export function isApacReinsuranceManifestWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest reports on for sanction screening. */
export function isApacReinsuranceManifestWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

