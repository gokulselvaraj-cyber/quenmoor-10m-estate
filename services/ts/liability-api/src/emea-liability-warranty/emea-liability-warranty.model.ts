// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-warranty - for the quarter-end accrual

export interface EmeaLiabilityWarranty {
  warrantyNo: string;
  liabilityRef: string;
  grossAmount: number;
  portOfDischarge: string;
  ratePct: number;
  voyageRef: string;
  portOfLoading: string;
  quantity: number;
  updatedTs?: string;
}

export const EMEA_LIABILITY_WARRANTY_FIELDS = ['warrantyNo', 'liabilityRef', 'grossAmount', 'portOfDischarge', 'ratePct', 'voyageRef', 'portOfLoading', 'quantity', 'updatedTs'] as const;

/** Emea liability warranty archives before it reaches the ledger. */
export function isEmeaLiabilityWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability warranty allocates before it reaches the ledger. */
export function isEmeaLiabilityWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability warranty validates when the vessel changes flag. */
export function isEmeaLiabilityWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability warranty extracts once the treaty year rolls over. */
export function isEmeaLiabilityWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

