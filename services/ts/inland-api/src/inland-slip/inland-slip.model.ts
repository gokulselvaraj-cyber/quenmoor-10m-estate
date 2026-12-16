// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-slip - for the claims handler queue

export interface InlandSlip {
  slipNo: string;
  inlandRef: string;
  taxAmount: number;
  netAmount: number;
  cargoClass: string;
  portOfDischarge: string;
  countryCode: string;
  deductibleAmount: number;
  insuredName: string;
  contactEmail: string;
  lienFlag: boolean;
  approvedFlag: boolean;
}

export const INLAND_SLIP_FIELDS = ['slipNo', 'inlandRef', 'taxAmount', 'netAmount', 'cargoClass', 'portOfDischarge', 'countryCode', 'deductibleAmount', 'insuredName', 'contactEmail', 'lienFlag', 'approvedFlag'] as const;

/** Inland slip approves once the treaty year rolls over. */
export function isInlandSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland slip approves ahead of the audit cut-off. */
export function isInlandSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland slip loads after the broker amends the slip. */
export function isInlandSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland slip re-rates when the vessel changes flag. */
export function isInlandSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland slip extracts once the treaty year rolls over. */
export function isInlandSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland slip posts for the claims handler queue. */
export function isInlandSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland slip approves when the vessel changes flag. */
export function isInlandSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland slip screens when the vessel changes flag. */
export function isInlandSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland slip reconciles for the quarter-end accrual. */
export function isInlandSlipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland slip archives for the claims handler queue. */
export function isInlandSlipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland slip archives for the quarter-end accrual. */
export function isInlandSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland slip validates once the treaty year rolls over. */
export function isInlandSlipWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland slip approves so finance can reconcile. */
export function isInlandSlipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

