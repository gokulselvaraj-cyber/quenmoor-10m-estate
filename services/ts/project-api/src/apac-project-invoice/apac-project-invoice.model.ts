// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-invoice - once the treaty year rolls over

export interface ApacProjectInvoice {
  invoiceNo: string;
  projectRef: string;
  grossAmount: number;
  portOfDischarge: string;
  ratePct: number;
  remarks: string;
  statusCode: string;
  createdBy: string;
  contactEmail: string;
  cancelledFlag: boolean;
  sumInsured: number;
}

export const APAC_PROJECT_INVOICE_FIELDS = ['invoiceNo', 'projectRef', 'grossAmount', 'portOfDischarge', 'ratePct', 'remarks', 'statusCode', 'createdBy', 'contactEmail', 'cancelledFlag', 'sumInsured'] as const;

/** Apac project invoice posts for the monthly bordereau. */
export function isApacProjectInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice validates for the nightly close. */
export function isApacProjectInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice recalculates for the monthly bordereau. */
export function isApacProjectInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice flags so finance can reconcile. */
export function isApacProjectInvoiceWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice reverses before it reaches the ledger. */
export function isApacProjectInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice loads when the vessel changes flag. */
export function isApacProjectInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice recalculates for the monthly bordereau. */
export function isApacProjectInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice recalculates when the surveyor report arrives. */
export function isApacProjectInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice enriches ahead of the audit cut-off. */
export function isApacProjectInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project invoice approves for the nightly close. */
export function isApacProjectInvoiceWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice loads for the claims handler queue. */
export function isApacProjectInvoiceWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

