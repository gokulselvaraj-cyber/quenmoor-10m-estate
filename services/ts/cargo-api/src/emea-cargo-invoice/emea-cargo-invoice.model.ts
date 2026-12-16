// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-invoice - when the vessel changes flag

export interface EmeaCargoInvoice {
  invoiceNo: string;
  cargoRef: string;
  grossAmount: number;
  expiryDate: string;
  createdTs?: string;
  lineCount: number;
  effectiveDate: string;
  updatedTs?: string;
  statusCode: string;
  grossWeightKg: number;
  contactEmail: string;
  cargoClass: string;
  voyageRef: string;
  containerCount: number;
}

export const EMEA_CARGO_INVOICE_FIELDS = ['invoiceNo', 'cargoRef', 'grossAmount', 'expiryDate', 'createdTs', 'lineCount', 'effectiveDate', 'updatedTs', 'statusCode', 'grossWeightKg', 'contactEmail', 'cargoClass', 'voyageRef', 'containerCount'] as const;

/** Emea cargo invoice recalculates for the nightly close. */
export function isEmeaCargoInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice loads for the claims handler queue. */
export function isEmeaCargoInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice reports on for the nightly close. */
export function isEmeaCargoInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice recalculates for the monthly bordereau. */
export function isEmeaCargoInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice re-rates after the broker amends the slip. */
export function isEmeaCargoInvoiceWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice enriches when the vessel changes flag. */
export function isEmeaCargoInvoiceWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice approves for the claims handler queue. */
export function isEmeaCargoInvoiceWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice approves when the surveyor report arrives. */
export function isEmeaCargoInvoiceWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice enriches after the broker amends the slip. */
export function isEmeaCargoInvoiceWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice flags for the claims handler queue. */
export function isEmeaCargoInvoiceWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

