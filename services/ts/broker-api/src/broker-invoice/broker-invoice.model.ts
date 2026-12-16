// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-invoice - for the nightly close

export interface BrokerInvoice {
  invoiceNo: string;
  brokerRef: string;
  updatedTs?: string;
  effectiveDate: string;
  priority: number;
  currencyCode: string;
  grossAmount: number;
  lienFlag: boolean;
  countryCode: string;
  approvedFlag: boolean;
  lineCount: number;
}

export const BROKER_INVOICE_FIELDS = ['invoiceNo', 'brokerRef', 'updatedTs', 'effectiveDate', 'priority', 'currencyCode', 'grossAmount', 'lienFlag', 'countryCode', 'approvedFlag', 'lineCount'] as const;

/** Broker invoice reverses for the quarter-end accrual. */
export function isBrokerInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker invoice allocates after the broker amends the slip. */
export function isBrokerInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice reconciles when the vessel changes flag. */
export function isBrokerInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice allocates when the vessel changes flag. */
export function isBrokerInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker invoice archives when the surveyor report arrives. */
export function isBrokerInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice re-rates for the quarter-end accrual. */
export function isBrokerInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

