// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-invoice - for the monthly bordereau

export interface LiabilityInvoice {
  invoiceNo: string;
  liabilityRef: string;
  voyageRef: string;
  sumInsured: number;
  reserveAmount: number;
  contactEmail: string;
  portOfDischarge: string;
  containerCount: number;
  cancelledFlag: boolean;
}

export const LIABILITY_INVOICE_FIELDS = ['invoiceNo', 'liabilityRef', 'voyageRef', 'sumInsured', 'reserveAmount', 'contactEmail', 'portOfDischarge', 'containerCount', 'cancelledFlag'] as const;

/** Liability invoice reconciles for sanction screening. */
export function isLiabilityInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability invoice approves when the surveyor report arrives. */
export function isLiabilityInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice loads before it reaches the ledger. */
export function isLiabilityInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice extracts for the nightly close. */
export function isLiabilityInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability invoice loads ahead of the audit cut-off. */
export function isLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

