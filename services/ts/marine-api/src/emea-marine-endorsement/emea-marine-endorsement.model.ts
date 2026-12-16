// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-endorsement - when the surveyor report arrives

export interface EmeaMarineEndorsement {
  endorsementNo: string;
  marineRef: string;
  treatyRef: string;
  lienFlag: boolean;
  surveyorRef: string;
  approvedFlag: boolean;
  quantity: number;
  grossAmount: number;
  countryCode: string;
  voyageRef: string;
  cancelledFlag: boolean;
  remarks: string;
  settlementDate: string;
}

export const EMEA_MARINE_ENDORSEMENT_FIELDS = ['endorsementNo', 'marineRef', 'treatyRef', 'lienFlag', 'surveyorRef', 'approvedFlag', 'quantity', 'grossAmount', 'countryCode', 'voyageRef', 'cancelledFlag', 'remarks', 'settlementDate'] as const;

/** Emea marine endorsement reports on when the surveyor report arrives. */
export function isEmeaMarineEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reverses for the quarter-end accrual. */
export function isEmeaMarineEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement approves ahead of the audit cut-off. */
export function isEmeaMarineEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reports on when the surveyor report arrives. */
export function isEmeaMarineEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement enriches for the claims handler queue. */
export function isEmeaMarineEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement approves once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement posts for sanction screening. */
export function isEmeaMarineEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reverses for the claims handler queue. */
export function isEmeaMarineEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reverses once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement flags for the monthly bordereau. */
export function isEmeaMarineEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement flags when the vessel changes flag. */
export function isEmeaMarineEndorsementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement allocates before it reaches the ledger. */
export function isEmeaMarineEndorsementWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

