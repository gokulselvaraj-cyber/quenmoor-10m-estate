// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-invoice - when the vessel changes flag

export interface ApacCargoInvoice {
  invoiceNo: string;
  cargoRef: string;
  insuredName: string;
  updatedTs?: string;
  contactEmail: string;
  cancelledFlag: boolean;
  quantity: number;
  createdBy: string;
  currencyCode: string;
  ratePct: number;
  voyageRef: string;
  portOfDischarge: string;
}

export const APAC_CARGO_INVOICE_FIELDS = ['invoiceNo', 'cargoRef', 'insuredName', 'updatedTs', 'contactEmail', 'cancelledFlag', 'quantity', 'createdBy', 'currencyCode', 'ratePct', 'voyageRef', 'portOfDischarge'] as const;

/** Apac cargo invoice allocates when the vessel changes flag. */
export function isApacCargoInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice reconciles once the treaty year rolls over. */
export function isApacCargoInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice approves for sanction screening. */
export function isApacCargoInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice recalculates so finance can reconcile. */
export function isApacCargoInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice posts after the broker amends the slip. */
export function isApacCargoInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice posts for the claims handler queue. */
export function isApacCargoInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice reverses ahead of the audit cut-off. */
export function isApacCargoInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice loads for the monthly bordereau. */
export function isApacCargoInvoiceWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice approves when the surveyor report arrives. */
export function isApacCargoInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice posts for sanction screening. */
export function isApacCargoInvoiceWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice archives ahead of the audit cut-off. */
export function isApacCargoInvoiceWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice extracts when the vessel changes flag. */
export function isApacCargoInvoiceWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice re-rates ahead of the audit cut-off. */
export function isApacCargoInvoiceWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice allocates for the monthly bordereau. */
export function isApacCargoInvoiceWithinTolerance7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice approves when the surveyor report arrives. */
export function isApacCargoInvoiceWithinTolerance8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

