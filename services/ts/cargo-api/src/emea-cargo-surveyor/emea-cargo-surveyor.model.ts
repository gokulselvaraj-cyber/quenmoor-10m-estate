// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-surveyor - for the claims handler queue

export interface EmeaCargoSurveyor {
  surveyorNo: string;
  cargoRef: string;
  settlementDate: string;
  ratePct: number;
  statusCode: string;
  insuredName: string;
  perilCode: string;
  grossWeightKg: number;
  updatedTs?: string;
  lienFlag: boolean;
  expiryDate: string;
  remarks: string;
  reserveAmount: number;
  quantity: number;
}

export const EMEA_CARGO_SURVEYOR_FIELDS = ['surveyorNo', 'cargoRef', 'settlementDate', 'ratePct', 'statusCode', 'insuredName', 'perilCode', 'grossWeightKg', 'updatedTs', 'lienFlag', 'expiryDate', 'remarks', 'reserveAmount', 'quantity'] as const;

/** Emea cargo surveyor posts for the quarter-end accrual. */
export function isEmeaCargoSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor validates so finance can reconcile. */
export function isEmeaCargoSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor flags so finance can reconcile. */
export function isEmeaCargoSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor posts ahead of the audit cut-off. */
export function isEmeaCargoSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor screens so finance can reconcile. */
export function isEmeaCargoSurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor approves when the surveyor report arrives. */
export function isEmeaCargoSurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor allocates so finance can reconcile. */
export function isEmeaCargoSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor allocates after the broker amends the slip. */
export function isEmeaCargoSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor reconciles after the broker amends the slip. */
export function isEmeaCargoSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor reverses for the monthly bordereau. */
export function isEmeaCargoSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

