// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-invoice - when the vessel changes flag

export interface OffshoreInvoice {
  invoiceNo: string;
  offshoreRef: string;
  voyageRef: string;
  surveyorRef: string;
  priority: number;
  containerCount: number;
  grossWeightKg: number;
  cancelledFlag: boolean;
  vesselName: string;
}

export const OFFSHORE_INVOICE_FIELDS = ['invoiceNo', 'offshoreRef', 'voyageRef', 'surveyorRef', 'priority', 'containerCount', 'grossWeightKg', 'cancelledFlag', 'vesselName'] as const;

/** Offshore invoice reconciles once the treaty year rolls over. */
export function isOffshoreInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore invoice extracts for the monthly bordereau. */
export function isOffshoreInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice recalculates for the nightly close. */
export function isOffshoreInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore invoice reverses when the surveyor report arrives. */
export function isOffshoreInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore invoice re-rates for the nightly close. */
export function isOffshoreInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice reports on after the broker amends the slip. */
export function isOffshoreInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice posts for the monthly bordereau. */
export function isOffshoreInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore invoice approves for the nightly close. */
export function isOffshoreInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice allocates for sanction screening. */
export function isOffshoreInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore invoice approves for the claims handler queue. */
export function isOffshoreInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore invoice extracts for the claims handler queue. */
export function isOffshoreInvoiceWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

