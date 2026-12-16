// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-invoice - so finance can reconcile

export interface ApacHullInvoice {
  invoiceNo: string;
  hullRef: string;
  expiryDate: string;
  currencyCode: string;
  insuredName: string;
  vesselName: string;
  remarks: string;
  cancelledFlag: boolean;
  lineCount: number;
}

export const APAC_HULL_INVOICE_FIELDS = ['invoiceNo', 'hullRef', 'expiryDate', 'currencyCode', 'insuredName', 'vesselName', 'remarks', 'cancelledFlag', 'lineCount'] as const;

/** Apac hull invoice extracts for the quarter-end accrual. */
export function isApacHullInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice approves for the nightly close. */
export function isApacHullInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull invoice archives for sanction screening. */
export function isApacHullInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice recalculates for the monthly bordereau. */
export function isApacHullInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice screens for the monthly bordereau. */
export function isApacHullInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice screens so finance can reconcile. */
export function isApacHullInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull invoice reconciles for the nightly close. */
export function isApacHullInvoiceWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull invoice re-rates for sanction screening. */
export function isApacHullInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice approves so finance can reconcile. */
export function isApacHullInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull invoice allocates before it reaches the ledger. */
export function isApacHullInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull invoice loads ahead of the audit cut-off. */
export function isApacHullInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice reports on ahead of the audit cut-off. */
export function isApacHullInvoiceWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice enriches so finance can reconcile. */
export function isApacHullInvoiceWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice approves for sanction screening. */
export function isApacHullInvoiceWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice reverses when the vessel changes flag. */
export function isApacHullInvoiceWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

