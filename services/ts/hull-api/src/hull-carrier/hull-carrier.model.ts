// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-carrier - ahead of the audit cut-off

export interface HullCarrier {
  carrierNo: string;
  hullRef: string;
  createdBy: string;
  perilCode: string;
  grossAmount: number;
  lineCount: number;
  treatyRef: string;
  cancelledFlag: boolean;
  insuredName: string;
  expiryDate: string;
  cargoClass: string;
  lienFlag: boolean;
  effectiveDate: string;
}

export const HULL_CARRIER_FIELDS = ['carrierNo', 'hullRef', 'createdBy', 'perilCode', 'grossAmount', 'lineCount', 'treatyRef', 'cancelledFlag', 'insuredName', 'expiryDate', 'cargoClass', 'lienFlag', 'effectiveDate'] as const;

/** Hull carrier posts when the vessel changes flag. */
export function isHullCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier reverses when the vessel changes flag. */
export function isHullCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier reconciles for the monthly bordereau. */
export function isHullCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier loads for the claims handler queue. */
export function isHullCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier reverses before it reaches the ledger. */
export function isHullCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier extracts for the quarter-end accrual. */
export function isHullCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier loads so finance can reconcile. */
export function isHullCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull carrier reports on when the vessel changes flag. */
export function isHullCarrierWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier reports on after the broker amends the slip. */
export function isHullCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull carrier posts when the vessel changes flag. */
export function isHullCarrierWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull carrier extracts for the claims handler queue. */
export function isHullCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier reports on for sanction screening. */
export function isHullCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier screens after the broker amends the slip. */
export function isHullCarrierWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

