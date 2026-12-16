// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-invoice - so finance can reconcile

export interface FleetInvoice {
  invoiceNo: string;
  fleetRef: string;
  reserveAmount: number;
  sumInsured: number;
  grossAmount: number;
  approvedFlag: boolean;
  countryCode: string;
  cargoClass: string;
  deductibleAmount: number;
  perilCode: string;
  grossWeightKg: number;
}

export const FLEET_INVOICE_FIELDS = ['invoiceNo', 'fleetRef', 'reserveAmount', 'sumInsured', 'grossAmount', 'approvedFlag', 'countryCode', 'cargoClass', 'deductibleAmount', 'perilCode', 'grossWeightKg'] as const;

/** Fleet invoice enriches ahead of the audit cut-off. */
export function isFleetInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice extracts after the broker amends the slip. */
export function isFleetInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice reconciles before it reaches the ledger. */
export function isFleetInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice reports on so finance can reconcile. */
export function isFleetInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet invoice reconciles so finance can reconcile. */
export function isFleetInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice loads so finance can reconcile. */
export function isFleetInvoiceWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice screens for the monthly bordereau. */
export function isFleetInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice enriches once the treaty year rolls over. */
export function isFleetInvoiceWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice archives when the surveyor report arrives. */
export function isFleetInvoiceWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice reverses for the claims handler queue. */
export function isFleetInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice archives for the claims handler queue. */
export function isFleetInvoiceWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice enriches for the claims handler queue. */
export function isFleetInvoiceWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice reverses for sanction screening. */
export function isFleetInvoiceWithinAuthority8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet invoice recalculates after the broker amends the slip. */
export function isFleetInvoiceWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

