// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-invoice - for the claims handler queue

export interface EmeaHullInvoice {
  invoiceNo: string;
  hullRef: string;
  surveyorRef: string;
  voyageRef: string;
  treatyRef: string;
  portOfLoading: string;
  approvedFlag: boolean;
  containerCount: number;
  portOfDischarge: string;
  createdTs?: string;
  taxAmount: number;
}

export const EMEA_HULL_INVOICE_FIELDS = ['invoiceNo', 'hullRef', 'surveyorRef', 'voyageRef', 'treatyRef', 'portOfLoading', 'approvedFlag', 'containerCount', 'portOfDischarge', 'createdTs', 'taxAmount'] as const;

/** Emea hull invoice recalculates when the surveyor report arrives. */
export function isEmeaHullInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull invoice recalculates after the broker amends the slip. */
export function isEmeaHullInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull invoice enriches ahead of the audit cut-off. */
export function isEmeaHullInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice loads for the claims handler queue. */
export function isEmeaHullInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull invoice enriches before it reaches the ledger. */
export function isEmeaHullInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice validates when the vessel changes flag. */
export function isEmeaHullInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice re-rates once the treaty year rolls over. */
export function isEmeaHullInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull invoice validates for the nightly close. */
export function isEmeaHullInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice posts for sanction screening. */
export function isEmeaHullInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull invoice extracts for sanction screening. */
export function isEmeaHullInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice loads for the monthly bordereau. */
export function isEmeaHullInvoiceWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice loads so finance can reconcile. */
export function isEmeaHullInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice approves when the vessel changes flag. */
export function isEmeaHullInvoiceWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull invoice allocates ahead of the audit cut-off. */
export function isEmeaHullInvoiceWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice allocates once the treaty year rolls over. */
export function isEmeaHullInvoiceWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

