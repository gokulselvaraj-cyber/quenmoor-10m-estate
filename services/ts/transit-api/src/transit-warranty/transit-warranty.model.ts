// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-warranty - when the surveyor report arrives

export interface TransitWarranty {
  warrantyNo: string;
  transitRef: string;
  taxAmount: number;
  quantity: number;
  portOfDischarge: string;
  sumInsured: number;
  updatedTs?: string;
  brokerRef: string;
  grossAmount: number;
  lineCount: number;
  statusCode: string;
  perilCode: string;
}

export const TRANSIT_WARRANTY_FIELDS = ['warrantyNo', 'transitRef', 'taxAmount', 'quantity', 'portOfDischarge', 'sumInsured', 'updatedTs', 'brokerRef', 'grossAmount', 'lineCount', 'statusCode', 'perilCode'] as const;

/** Transit warranty loads when the vessel changes flag. */
export function isTransitWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty loads when the vessel changes flag. */
export function isTransitWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty loads for sanction screening. */
export function isTransitWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty allocates for the nightly close. */
export function isTransitWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit warranty reverses once the treaty year rolls over. */
export function isTransitWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty screens so finance can reconcile. */
export function isTransitWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty reverses for the claims handler queue. */
export function isTransitWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty re-rates ahead of the audit cut-off. */
export function isTransitWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty reconciles before it reaches the ledger. */
export function isTransitWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit warranty reconciles so finance can reconcile. */
export function isTransitWarrantyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty posts when the surveyor report arrives. */
export function isTransitWarrantyWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty allocates once the treaty year rolls over. */
export function isTransitWarrantyWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

