// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-invoice - after the broker amends the slip

export interface ApacMarineInvoice {
  invoiceNo: string;
  marineRef: string;
  contactEmail: string;
  createdTs?: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  treatyRef: string;
  lineCount: number;
  voyageRef: string;
  effectiveDate: string;
  currencyCode: string;
  createdBy: string;
}

export const APAC_MARINE_INVOICE_FIELDS = ['invoiceNo', 'marineRef', 'contactEmail', 'createdTs', 'deductibleAmount', 'cancelledFlag', 'treatyRef', 'lineCount', 'voyageRef', 'effectiveDate', 'currencyCode', 'createdBy'] as const;

/** Apac marine invoice reconciles for the quarter-end accrual. */
export function isApacMarineInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice reports on once the treaty year rolls over. */
export function isApacMarineInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice reports on once the treaty year rolls over. */
export function isApacMarineInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine invoice re-rates when the surveyor report arrives. */
export function isApacMarineInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice approves for the claims handler queue. */
export function isApacMarineInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice re-rates for the nightly close. */
export function isApacMarineInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

