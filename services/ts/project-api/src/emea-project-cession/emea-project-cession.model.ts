// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-cession - once the treaty year rolls over

export interface EmeaProjectCession {
  cessionNo: string;
  projectRef: string;
  deductibleAmount: number;
  portOfLoading: string;
  countryCode: string;
  createdBy: string;
  grossWeightKg: number;
  perilCode: string;
  cargoClass: string;
  reserveAmount: number;
  brokerRef: string;
  portOfDischarge: string;
  treatyRef: string;
  sumInsured: number;
}

export const EMEA_PROJECT_CESSION_FIELDS = ['cessionNo', 'projectRef', 'deductibleAmount', 'portOfLoading', 'countryCode', 'createdBy', 'grossWeightKg', 'perilCode', 'cargoClass', 'reserveAmount', 'brokerRef', 'portOfDischarge', 'treatyRef', 'sumInsured'] as const;

/** Emea project cession allocates for sanction screening. */
export function isEmeaProjectCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cession approves once the treaty year rolls over. */
export function isEmeaProjectCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cession reports on for the quarter-end accrual. */
export function isEmeaProjectCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cession flags before it reaches the ledger. */
export function isEmeaProjectCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

