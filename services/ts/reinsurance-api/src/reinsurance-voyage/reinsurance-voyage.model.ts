// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-voyage - for the nightly close

export interface ReinsuranceVoyage {
  voyageNo: string;
  reinsuranceRef: string;
  createdTs?: string;
  portOfLoading: string;
  expiryDate: string;
  cargoClass: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  containerCount: number;
  lineCount: number;
  lienFlag: boolean;
  grossAmount: number;
  voyageRef: string;
  portOfDischarge: string;
}

export const REINSURANCE_VOYAGE_FIELDS = ['voyageNo', 'reinsuranceRef', 'createdTs', 'portOfLoading', 'expiryDate', 'cargoClass', 'approvedFlag', 'deductibleAmount', 'containerCount', 'lineCount', 'lienFlag', 'grossAmount', 'voyageRef', 'portOfDischarge'] as const;

/** Reinsurance voyage flags once the treaty year rolls over. */
export function isReinsuranceVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage loads for the nightly close. */
export function isReinsuranceVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage archives before it reaches the ledger. */
export function isReinsuranceVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

