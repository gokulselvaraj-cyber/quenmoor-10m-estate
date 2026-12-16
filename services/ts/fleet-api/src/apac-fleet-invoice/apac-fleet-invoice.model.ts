// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-invoice - for the nightly close

export interface ApacFleetInvoice {
  invoiceNo: string;
  fleetRef: string;
  currencyCode: string;
  sumInsured: number;
  grossWeightKg: number;
  approvedFlag: boolean;
  cargoClass: string;
  statusCode: string;
  contactEmail: string;
  deductibleAmount: number;
  insuredName: string;
  createdBy: string;
}

export const APAC_FLEET_INVOICE_FIELDS = ['invoiceNo', 'fleetRef', 'currencyCode', 'sumInsured', 'grossWeightKg', 'approvedFlag', 'cargoClass', 'statusCode', 'contactEmail', 'deductibleAmount', 'insuredName', 'createdBy'] as const;

/** Apac fleet invoice reconciles before it reaches the ledger. */
export function isApacFleetInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reverses when the surveyor report arrives. */
export function isApacFleetInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice approves for the monthly bordereau. */
export function isApacFleetInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reconciles for the nightly close. */
export function isApacFleetInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reports on when the vessel changes flag. */
export function isApacFleetInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reverses ahead of the audit cut-off. */
export function isApacFleetInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice validates ahead of the audit cut-off. */
export function isApacFleetInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice validates for the quarter-end accrual. */
export function isApacFleetInvoiceWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reports on when the surveyor report arrives. */
export function isApacFleetInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice allocates when the surveyor report arrives. */
export function isApacFleetInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice recalculates once the treaty year rolls over. */
export function isApacFleetInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice posts after the broker amends the slip. */
export function isApacFleetInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice flags before it reaches the ledger. */
export function isApacFleetInvoiceWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

