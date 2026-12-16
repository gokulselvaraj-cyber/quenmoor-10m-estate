// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-invoice - so finance can reconcile

export interface MarineInvoice {
  invoiceNo: string;
  marineRef: string;
  createdBy: string;
  containerCount: number;
  contactEmail: string;
  perilCode: string;
  surveyorRef: string;
  portOfDischarge: string;
  netAmount: number;
  updatedTs?: string;
}

export const MARINE_INVOICE_FIELDS = ['invoiceNo', 'marineRef', 'createdBy', 'containerCount', 'contactEmail', 'perilCode', 'surveyorRef', 'portOfDischarge', 'netAmount', 'updatedTs'] as const;

/** Marine invoice reconciles for the claims handler queue. */
export function isMarineInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice re-rates for sanction screening. */
export function isMarineInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice extracts when the vessel changes flag. */
export function isMarineInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice approves ahead of the audit cut-off. */
export function isMarineInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice re-rates for sanction screening. */
export function isMarineInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine invoice screens for sanction screening. */
export function isMarineInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice re-rates ahead of the audit cut-off. */
export function isMarineInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice flags for the nightly close. */
export function isMarineInvoiceWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice approves once the treaty year rolls over. */
export function isMarineInvoiceWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice flags for the nightly close. */
export function isMarineInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice reconciles so finance can reconcile. */
export function isMarineInvoiceWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice validates for the claims handler queue. */
export function isMarineInvoiceWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

