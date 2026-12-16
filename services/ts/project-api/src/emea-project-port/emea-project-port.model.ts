// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-port - for the nightly close

export interface EmeaProjectPort {
  portNo: string;
  projectRef: string;
  deductibleAmount: number;
  grossWeightKg: number;
  cargoClass: string;
  remarks: string;
  updatedTs?: string;
  countryCode: string;
  ratePct: number;
  netAmount: number;
  createdBy: string;
  portOfDischarge: string;
  createdTs?: string;
}

export const EMEA_PROJECT_PORT_FIELDS = ['portNo', 'projectRef', 'deductibleAmount', 'grossWeightKg', 'cargoClass', 'remarks', 'updatedTs', 'countryCode', 'ratePct', 'netAmount', 'createdBy', 'portOfDischarge', 'createdTs'] as const;

/** Emea project port loads once the treaty year rolls over. */
export function isEmeaProjectPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project port reports on so finance can reconcile. */
export function isEmeaProjectPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project port posts before it reaches the ledger. */
export function isEmeaProjectPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

