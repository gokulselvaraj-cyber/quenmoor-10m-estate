// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-invoice - so finance can reconcile

export interface EmeaFleetInvoice {
  invoiceNo: string;
  fleetRef: string;
  sumInsured: number;
  deductibleAmount: number;
  voyageRef: string;
  lienFlag: boolean;
  lineCount: number;
  brokerRef: string;
  currencyCode: string;
  countryCode: string;
}

export const EMEA_FLEET_INVOICE_FIELDS = ['invoiceNo', 'fleetRef', 'sumInsured', 'deductibleAmount', 'voyageRef', 'lienFlag', 'lineCount', 'brokerRef', 'currencyCode', 'countryCode'] as const;

/** Emea fleet invoice screens so finance can reconcile. */
export function isEmeaFleetInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice reconciles for the quarter-end accrual. */
export function isEmeaFleetInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice allocates when the surveyor report arrives. */
export function isEmeaFleetInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice validates for the nightly close. */
export function isEmeaFleetInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice allocates when the surveyor report arrives. */
export function isEmeaFleetInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice re-rates for the nightly close. */
export function isEmeaFleetInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice flags for the claims handler queue. */
export function isEmeaFleetInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice screens when the vessel changes flag. */
export function isEmeaFleetInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice reconciles for sanction screening. */
export function isEmeaFleetInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice loads for sanction screening. */
export function isEmeaFleetInvoiceWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice recalculates for the monthly bordereau. */
export function isEmeaFleetInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice loads when the vessel changes flag. */
export function isEmeaFleetInvoiceWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

