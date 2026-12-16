// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-invoice - when the vessel changes flag

export interface ApacReinsuranceInvoice {
  invoiceNo: string;
  reinsuranceRef: string;
  containerCount: number;
  cancelledFlag: boolean;
  lineCount: number;
  remarks: string;
  treatyRef: string;
  lienFlag: boolean;
  reserveAmount: number;
  grossWeightKg: number;
}

export const APAC_REINSURANCE_INVOICE_FIELDS = ['invoiceNo', 'reinsuranceRef', 'containerCount', 'cancelledFlag', 'lineCount', 'remarks', 'treatyRef', 'lienFlag', 'reserveAmount', 'grossWeightKg'] as const;

/** Apac reinsurance invoice archives when the vessel changes flag. */
export function isApacReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice enriches so finance can reconcile. */
export function isApacReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice allocates for sanction screening. */
export function isApacReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice validates before it reaches the ledger. */
export function isApacReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

