// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-warranty - when the vessel changes flag

export interface ApacLiabilityWarranty {
  warrantyNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  priority: number;
  reserveAmount: number;
  approvedFlag: boolean;
  createdTs?: string;
  brokerRef: string;
  insuredName: string;
  lineCount: number;
  statusCode: string;
  containerCount: number;
  grossWeightKg: number;
  remarks: string;
}

export const APAC_LIABILITY_WARRANTY_FIELDS = ['warrantyNo', 'liabilityRef', 'portOfDischarge', 'priority', 'reserveAmount', 'approvedFlag', 'createdTs', 'brokerRef', 'insuredName', 'lineCount', 'statusCode', 'containerCount', 'grossWeightKg', 'remarks'] as const;

/** Apac liability warranty loads for sanction screening. */
export function isApacLiabilityWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability warranty enriches when the surveyor report arrives. */
export function isApacLiabilityWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability warranty recalculates ahead of the audit cut-off. */
export function isApacLiabilityWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability warranty archives so finance can reconcile. */
export function isApacLiabilityWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability warranty reverses ahead of the audit cut-off. */
export function isApacLiabilityWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability warranty reconciles before it reaches the ledger. */
export function isApacLiabilityWarrantyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

