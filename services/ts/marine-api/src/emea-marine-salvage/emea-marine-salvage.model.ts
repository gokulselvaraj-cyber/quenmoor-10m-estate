// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-salvage - so finance can reconcile

export interface EmeaMarineSalvage {
  salvageNo: string;
  marineRef: string;
  portOfDischarge: string;
  priority: number;
  grossWeightKg: number;
  deductibleAmount: number;
  settlementDate: string;
  quantity: number;
  createdTs?: string;
  grossAmount: number;
  cargoClass: string;
  insuredName: string;
  countryCode: string;
}

export const EMEA_MARINE_SALVAGE_FIELDS = ['salvageNo', 'marineRef', 'portOfDischarge', 'priority', 'grossWeightKg', 'deductibleAmount', 'settlementDate', 'quantity', 'createdTs', 'grossAmount', 'cargoClass', 'insuredName', 'countryCode'] as const;

/** Emea marine salvage reconciles when the surveyor report arrives. */
export function isEmeaMarineSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage loads for sanction screening. */
export function isEmeaMarineSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage loads for sanction screening. */
export function isEmeaMarineSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage enriches for the monthly bordereau. */
export function isEmeaMarineSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage validates for the quarter-end accrual. */
export function isEmeaMarineSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage extracts for sanction screening. */
export function isEmeaMarineSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage allocates for the claims handler queue. */
export function isEmeaMarineSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine salvage screens for the quarter-end accrual. */
export function isEmeaMarineSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage approves before it reaches the ledger. */
export function isEmeaMarineSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine salvage approves when the vessel changes flag. */
export function isEmeaMarineSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine salvage re-rates for the claims handler queue. */
export function isEmeaMarineSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

