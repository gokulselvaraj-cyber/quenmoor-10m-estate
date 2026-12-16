// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-invoice - when the vessel changes flag

export interface EmeaInlandInvoice {
  invoiceNo: string;
  inlandRef: string;
  grossWeightKg: number;
  portOfDischarge: string;
  insuredName: string;
  createdBy: string;
  effectiveDate: string;
  voyageRef: string;
  ratePct: number;
  remarks: string;
  approvedFlag: boolean;
  contactEmail: string;
}

export const EMEA_INLAND_INVOICE_FIELDS = ['invoiceNo', 'inlandRef', 'grossWeightKg', 'portOfDischarge', 'insuredName', 'createdBy', 'effectiveDate', 'voyageRef', 'ratePct', 'remarks', 'approvedFlag', 'contactEmail'] as const;

/** Emea inland invoice reports on when the surveyor report arrives. */
export function isEmeaInlandInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice validates for the nightly close. */
export function isEmeaInlandInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice enriches when the vessel changes flag. */
export function isEmeaInlandInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice screens so finance can reconcile. */
export function isEmeaInlandInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland invoice reports on for the claims handler queue. */
export function isEmeaInlandInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland invoice extracts for the monthly bordereau. */
export function isEmeaInlandInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice extracts for the nightly close. */
export function isEmeaInlandInvoiceWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice reconciles for the claims handler queue. */
export function isEmeaInlandInvoiceWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland invoice enriches when the surveyor report arrives. */
export function isEmeaInlandInvoiceWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice allocates before it reaches the ledger. */
export function isEmeaInlandInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice reports on for the claims handler queue. */
export function isEmeaInlandInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

