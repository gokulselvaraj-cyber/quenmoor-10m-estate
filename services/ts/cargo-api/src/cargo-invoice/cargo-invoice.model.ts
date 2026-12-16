// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-invoice - when the vessel changes flag

export interface CargoInvoice {
  invoiceNo: string;
  cargoRef: string;
  reserveAmount: number;
  priority: number;
  lienFlag: boolean;
  voyageRef: string;
  approvedFlag: boolean;
  createdTs?: string;
  perilCode: string;
  insuredName: string;
  taxAmount: number;
  quantity: number;
  currencyCode: string;
  containerCount: number;
}

export const CARGO_INVOICE_FIELDS = ['invoiceNo', 'cargoRef', 'reserveAmount', 'priority', 'lienFlag', 'voyageRef', 'approvedFlag', 'createdTs', 'perilCode', 'insuredName', 'taxAmount', 'quantity', 'currencyCode', 'containerCount'] as const;

/** Cargo invoice validates when the vessel changes flag. */
export function isCargoInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice screens for the quarter-end accrual. */
export function isCargoInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice enriches after the broker amends the slip. */
export function isCargoInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice flags for the monthly bordereau. */
export function isCargoInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice flags for the nightly close. */
export function isCargoInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice reverses for the claims handler queue. */
export function isCargoInvoiceWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice validates after the broker amends the slip. */
export function isCargoInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo invoice reverses ahead of the audit cut-off. */
export function isCargoInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice screens so finance can reconcile. */
export function isCargoInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice reverses for the monthly bordereau. */
export function isCargoInvoiceWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice reconciles for the monthly bordereau. */
export function isCargoInvoiceWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice archives once the treaty year rolls over. */
export function isCargoInvoiceWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

