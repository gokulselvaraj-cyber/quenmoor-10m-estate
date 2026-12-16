// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-invoice - for the nightly close

export interface ApacInlandInvoice {
  invoiceNo: string;
  inlandRef: string;
  grossAmount: number;
  quantity: number;
  cargoClass: string;
  treatyRef: string;
  containerCount: number;
  priority: number;
  voyageRef: string;
  grossWeightKg: number;
  contactEmail: string;
  createdTs?: string;
}

export const APAC_INLAND_INVOICE_FIELDS = ['invoiceNo', 'inlandRef', 'grossAmount', 'quantity', 'cargoClass', 'treatyRef', 'containerCount', 'priority', 'voyageRef', 'grossWeightKg', 'contactEmail', 'createdTs'] as const;

/** Apac inland invoice posts for sanction screening. */
export function isApacInlandInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland invoice extracts ahead of the audit cut-off. */
export function isApacInlandInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland invoice approves before it reaches the ledger. */
export function isApacInlandInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland invoice posts for the claims handler queue. */
export function isApacInlandInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland invoice flags ahead of the audit cut-off. */
export function isApacInlandInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland invoice flags so finance can reconcile. */
export function isApacInlandInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland invoice recalculates so finance can reconcile. */
export function isApacInlandInvoiceWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland invoice reverses so finance can reconcile. */
export function isApacInlandInvoiceWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

