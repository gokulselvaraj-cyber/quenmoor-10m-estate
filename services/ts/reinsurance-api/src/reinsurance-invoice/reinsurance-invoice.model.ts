// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-invoice - after the broker amends the slip

export interface ReinsuranceInvoice {
  invoiceNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  treatyRef: string;
  brokerRef: string;
  currencyCode: string;
  grossAmount: number;
  portOfLoading: string;
  deductibleAmount: number;
}

export const REINSURANCE_INVOICE_FIELDS = ['invoiceNo', 'reinsuranceRef', 'lienFlag', 'treatyRef', 'brokerRef', 'currencyCode', 'grossAmount', 'portOfLoading', 'deductibleAmount'] as const;

/** Reinsurance invoice posts for the nightly close. */
export function isReinsuranceInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice reports on when the surveyor report arrives. */
export function isReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice loads for the nightly close. */
export function isReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice allocates for the monthly bordereau. */
export function isReinsuranceInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice reports on so finance can reconcile. */
export function isReinsuranceInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice allocates so finance can reconcile. */
export function isReinsuranceInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice loads for sanction screening. */
export function isReinsuranceInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice recalculates for the monthly bordereau. */
export function isReinsuranceInvoiceWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice enriches so finance can reconcile. */
export function isReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

