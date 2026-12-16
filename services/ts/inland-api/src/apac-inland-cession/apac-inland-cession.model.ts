// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cession - for sanction screening

export interface ApacInlandCession {
  cessionNo: string;
  inlandRef: string;
  taxAmount: number;
  insuredName: string;
  statusCode: string;
  portOfDischarge: string;
  settlementDate: string;
  grossWeightKg: number;
  perilCode: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
}

export const APAC_INLAND_CESSION_FIELDS = ['cessionNo', 'inlandRef', 'taxAmount', 'insuredName', 'statusCode', 'portOfDischarge', 'settlementDate', 'grossWeightKg', 'perilCode', 'lienFlag', 'cancelledFlag'] as const;

/** Apac inland cession validates for the monthly bordereau. */
export function isApacInlandCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession validates before it reaches the ledger. */
export function isApacInlandCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cession approves once the treaty year rolls over. */
export function isApacInlandCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cession reconciles when the vessel changes flag. */
export function isApacInlandCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

