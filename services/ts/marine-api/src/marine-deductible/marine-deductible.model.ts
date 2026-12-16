// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-deductible - once the treaty year rolls over

export interface MarineDeductible {
  deductibleNo: string;
  marineRef: string;
  createdBy: string;
  createdTs?: string;
  lineCount: number;
  sumInsured: number;
  updatedTs?: string;
  statusCode: string;
  reserveAmount: number;
  insuredName: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  grossAmount: number;
  priority: number;
}

export const MARINE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'marineRef', 'createdBy', 'createdTs', 'lineCount', 'sumInsured', 'updatedTs', 'statusCode', 'reserveAmount', 'insuredName', 'portOfDischarge', 'cancelledFlag', 'grossAmount', 'priority'] as const;

/** Marine deductible approves for the nightly close. */
export function isMarineDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine deductible recalculates before it reaches the ledger. */
export function isMarineDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine deductible enriches when the vessel changes flag. */
export function isMarineDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine deductible reports on once the treaty year rolls over. */
export function isMarineDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

