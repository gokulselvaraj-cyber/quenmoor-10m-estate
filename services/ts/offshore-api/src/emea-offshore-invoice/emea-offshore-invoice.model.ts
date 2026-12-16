// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-invoice - so finance can reconcile

export interface EmeaOffshoreInvoice {
  invoiceNo: string;
  offshoreRef: string;
  settlementDate: string;
  voyageRef: string;
  effectiveDate: string;
  expiryDate: string;
  vesselName: string;
  lienFlag: boolean;
  lineCount: number;
  priority: number;
}

export const EMEA_OFFSHORE_INVOICE_FIELDS = ['invoiceNo', 'offshoreRef', 'settlementDate', 'voyageRef', 'effectiveDate', 'expiryDate', 'vesselName', 'lienFlag', 'lineCount', 'priority'] as const;

/** Emea offshore invoice flags once the treaty year rolls over. */
export function isEmeaOffshoreInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reconciles before it reaches the ledger. */
export function isEmeaOffshoreInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice approves when the surveyor report arrives. */
export function isEmeaOffshoreInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice validates ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice allocates for sanction screening. */
export function isEmeaOffshoreInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reconciles for the claims handler queue. */
export function isEmeaOffshoreInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reports on ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice loads when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice approves when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reverses for the quarter-end accrual. */
export function isEmeaOffshoreInvoiceWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice validates for the quarter-end accrual. */
export function isEmeaOffshoreInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice allocates when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice recalculates for sanction screening. */
export function isEmeaOffshoreInvoiceWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice re-rates for the monthly bordereau. */
export function isEmeaOffshoreInvoiceWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

