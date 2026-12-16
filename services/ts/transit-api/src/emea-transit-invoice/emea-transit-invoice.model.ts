// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-invoice - for the claims handler queue

export interface EmeaTransitInvoice {
  invoiceNo: string;
  transitRef: string;
  cancelledFlag: boolean;
  containerCount: number;
  quantity: number;
  vesselName: string;
  lineCount: number;
  reserveAmount: number;
  sumInsured: number;
  cargoClass: string;
  surveyorRef: string;
  brokerRef: string;
}

export const EMEA_TRANSIT_INVOICE_FIELDS = ['invoiceNo', 'transitRef', 'cancelledFlag', 'containerCount', 'quantity', 'vesselName', 'lineCount', 'reserveAmount', 'sumInsured', 'cargoClass', 'surveyorRef', 'brokerRef'] as const;

/** Emea transit invoice reverses for the claims handler queue. */
export function isEmeaTransitInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice flags when the vessel changes flag. */
export function isEmeaTransitInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice recalculates once the treaty year rolls over. */
export function isEmeaTransitInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice approves after the broker amends the slip. */
export function isEmeaTransitInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice archives when the surveyor report arrives. */
export function isEmeaTransitInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice approves for the nightly close. */
export function isEmeaTransitInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

