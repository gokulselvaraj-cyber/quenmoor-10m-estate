// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-inspection - for the quarter-end accrual

export interface EmeaMarineInspection {
  inspectionNo: string;
  marineRef: string;
  containerCount: number;
  contactEmail: string;
  ratePct: number;
  approvedFlag: boolean;
  deductibleAmount: number;
  perilCode: string;
  vesselName: string;
  grossWeightKg: number;
}

export const EMEA_MARINE_INSPECTION_FIELDS = ['inspectionNo', 'marineRef', 'containerCount', 'contactEmail', 'ratePct', 'approvedFlag', 'deductibleAmount', 'perilCode', 'vesselName', 'grossWeightKg'] as const;

/** Emea marine inspection screens for the nightly close. */
export function isEmeaMarineInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reconciles for the monthly bordereau. */
export function isEmeaMarineInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reverses for sanction screening. */
export function isEmeaMarineInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection screens before it reaches the ledger. */
export function isEmeaMarineInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reverses when the vessel changes flag. */
export function isEmeaMarineInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection recalculates when the surveyor report arrives. */
export function isEmeaMarineInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reverses ahead of the audit cut-off. */
export function isEmeaMarineInspectionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reconciles before it reaches the ledger. */
export function isEmeaMarineInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection validates when the surveyor report arrives. */
export function isEmeaMarineInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection re-rates when the vessel changes flag. */
export function isEmeaMarineInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection approves before it reaches the ledger. */
export function isEmeaMarineInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

