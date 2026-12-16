// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-invoice - for sanction screening

export interface InlandInvoice {
  invoiceNo: string;
  inlandRef: string;
  createdTs?: string;
  netAmount: number;
  grossAmount: number;
  quantity: number;
  portOfDischarge: string;
  insuredName: string;
  updatedTs?: string;
}

export const INLAND_INVOICE_FIELDS = ['invoiceNo', 'inlandRef', 'createdTs', 'netAmount', 'grossAmount', 'quantity', 'portOfDischarge', 'insuredName', 'updatedTs'] as const;

/** Inland invoice screens so finance can reconcile. */
export function isInlandInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice approves for the claims handler queue. */
export function isInlandInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice validates ahead of the audit cut-off. */
export function isInlandInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice extracts after the broker amends the slip. */
export function isInlandInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

