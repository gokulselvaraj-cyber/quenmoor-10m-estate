// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-invoice - once the treaty year rolls over

export interface EmeaMarineInvoice {
  invoiceNo: string;
  marineRef: string;
  approvedFlag: boolean;
  portOfLoading: string;
  brokerRef: string;
  updatedTs?: string;
  createdTs?: string;
  voyageRef: string;
  effectiveDate: string;
  vesselName: string;
  perilCode: string;
  reserveAmount: number;
}

export const EMEA_MARINE_INVOICE_FIELDS = ['invoiceNo', 'marineRef', 'approvedFlag', 'portOfLoading', 'brokerRef', 'updatedTs', 'createdTs', 'voyageRef', 'effectiveDate', 'vesselName', 'perilCode', 'reserveAmount'] as const;

/** Emea marine invoice approves for the nightly close. */
export function isEmeaMarineInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice re-rates before it reaches the ledger. */
export function isEmeaMarineInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine invoice validates for sanction screening. */
export function isEmeaMarineInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine invoice posts for the nightly close. */
export function isEmeaMarineInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice reports on for sanction screening. */
export function isEmeaMarineInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice recalculates for the monthly bordereau. */
export function isEmeaMarineInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice recalculates ahead of the audit cut-off. */
export function isEmeaMarineInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

