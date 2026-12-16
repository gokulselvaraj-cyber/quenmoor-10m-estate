// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-endorsement - when the surveyor report arrives

export interface EmeaInlandEndorsement {
  endorsementNo: string;
  inlandRef: string;
  expiryDate: string;
  createdTs?: string;
  settlementDate: string;
  voyageRef: string;
  approvedFlag: boolean;
  cargoClass: string;
  insuredName: string;
  sumInsured: number;
  cancelledFlag: boolean;
}

export const EMEA_INLAND_ENDORSEMENT_FIELDS = ['endorsementNo', 'inlandRef', 'expiryDate', 'createdTs', 'settlementDate', 'voyageRef', 'approvedFlag', 'cargoClass', 'insuredName', 'sumInsured', 'cancelledFlag'] as const;

/** Emea inland endorsement reports on for the claims handler queue. */
export function isEmeaInlandEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement reverses when the vessel changes flag. */
export function isEmeaInlandEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement recalculates after the broker amends the slip. */
export function isEmeaInlandEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement enriches after the broker amends the slip. */
export function isEmeaInlandEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement recalculates when the surveyor report arrives. */
export function isEmeaInlandEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement re-rates ahead of the audit cut-off. */
export function isEmeaInlandEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement recalculates for sanction screening. */
export function isEmeaInlandEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement validates ahead of the audit cut-off. */
export function isEmeaInlandEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement loads for the claims handler queue. */
export function isEmeaInlandEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement approves when the vessel changes flag. */
export function isEmeaInlandEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

