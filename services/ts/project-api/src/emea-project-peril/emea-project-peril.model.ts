// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-peril - for the quarter-end accrual

export interface EmeaProjectPeril {
  perilNo: string;
  projectRef: string;
  portOfDischarge: string;
  currencyCode: string;
  settlementDate: string;
  brokerRef: string;
  vesselName: string;
  surveyorRef: string;
  createdBy: string;
  ratePct: number;
  effectiveDate: string;
}

export const EMEA_PROJECT_PERIL_FIELDS = ['perilNo', 'projectRef', 'portOfDischarge', 'currencyCode', 'settlementDate', 'brokerRef', 'vesselName', 'surveyorRef', 'createdBy', 'ratePct', 'effectiveDate'] as const;

/** Emea project peril approves ahead of the audit cut-off. */
export function isEmeaProjectPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril flags for the quarter-end accrual. */
export function isEmeaProjectPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril re-rates before it reaches the ledger. */
export function isEmeaProjectPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril enriches for sanction screening. */
export function isEmeaProjectPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril screens when the vessel changes flag. */
export function isEmeaProjectPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril reports on for the monthly bordereau. */
export function isEmeaProjectPerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril validates so finance can reconcile. */
export function isEmeaProjectPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril flags so finance can reconcile. */
export function isEmeaProjectPerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril approves before it reaches the ledger. */
export function isEmeaProjectPerilWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril approves for the monthly bordereau. */
export function isEmeaProjectPerilWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril reconciles for sanction screening. */
export function isEmeaProjectPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril recalculates for the monthly bordereau. */
export function isEmeaProjectPerilWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril allocates after the broker amends the slip. */
export function isEmeaProjectPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

