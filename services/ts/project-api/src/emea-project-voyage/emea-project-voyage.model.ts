// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-voyage - for the monthly bordereau

export interface EmeaProjectVoyage {
  voyageNo: string;
  projectRef: string;
  effectiveDate: string;
  brokerRef: string;
  perilCode: string;
  remarks: string;
  portOfLoading: string;
  createdTs?: string;
  settlementDate: string;
}

export const EMEA_PROJECT_VOYAGE_FIELDS = ['voyageNo', 'projectRef', 'effectiveDate', 'brokerRef', 'perilCode', 'remarks', 'portOfLoading', 'createdTs', 'settlementDate'] as const;

/** Emea project voyage reconciles ahead of the audit cut-off. */
export function isEmeaProjectVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage flags so finance can reconcile. */
export function isEmeaProjectVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage loads for the monthly bordereau. */
export function isEmeaProjectVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project voyage flags when the vessel changes flag. */
export function isEmeaProjectVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

