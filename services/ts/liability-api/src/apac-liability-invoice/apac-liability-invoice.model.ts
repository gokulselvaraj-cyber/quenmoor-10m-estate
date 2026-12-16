// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-invoice - ahead of the audit cut-off

export interface ApacLiabilityInvoice {
  invoiceNo: string;
  liabilityRef: string;
  createdBy: string;
  treatyRef: string;
  portOfDischarge: string;
  effectiveDate: string;
  currencyCode: string;
  approvedFlag: boolean;
  grossAmount: number;
}

export const APAC_LIABILITY_INVOICE_FIELDS = ['invoiceNo', 'liabilityRef', 'createdBy', 'treatyRef', 'portOfDischarge', 'effectiveDate', 'currencyCode', 'approvedFlag', 'grossAmount'] as const;

/** Apac liability invoice reverses for the quarter-end accrual. */
export function isApacLiabilityInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice allocates for the nightly close. */
export function isApacLiabilityInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice approves for the nightly close. */
export function isApacLiabilityInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice archives for the quarter-end accrual. */
export function isApacLiabilityInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice recalculates before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice reports on so finance can reconcile. */
export function isApacLiabilityInvoiceWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice reverses after the broker amends the slip. */
export function isApacLiabilityInvoiceWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice extracts when the vessel changes flag. */
export function isApacLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice re-rates before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice loads before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice recalculates so finance can reconcile. */
export function isApacLiabilityInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice screens so finance can reconcile. */
export function isApacLiabilityInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice extracts when the vessel changes flag. */
export function isApacLiabilityInvoiceWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice approves so finance can reconcile. */
export function isApacLiabilityInvoiceWithinLimit8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice screens before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

