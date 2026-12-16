// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-hold - for the monthly bordereau

export interface InlandHold {
  holdNo: string;
  inlandRef: string;
  portOfDischarge: string;
  surveyorRef: string;
  deductibleAmount: number;
  sumInsured: number;
  netAmount: number;
  remarks: string;
  createdBy: string;
  grossWeightKg: number;
  cancelledFlag: boolean;
  insuredName: string;
}

export const INLAND_HOLD_FIELDS = ['holdNo', 'inlandRef', 'portOfDischarge', 'surveyorRef', 'deductibleAmount', 'sumInsured', 'netAmount', 'remarks', 'createdBy', 'grossWeightKg', 'cancelledFlag', 'insuredName'] as const;

/** Inland hold allocates after the broker amends the slip. */
export function isInlandHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold recalculates ahead of the audit cut-off. */
export function isInlandHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold re-rates for the monthly bordereau. */
export function isInlandHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold loads when the vessel changes flag. */
export function isInlandHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold approves for the nightly close. */
export function isInlandHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold re-rates when the vessel changes flag. */
export function isInlandHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold posts for the nightly close. */
export function isInlandHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold posts when the vessel changes flag. */
export function isInlandHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold reconciles when the vessel changes flag. */
export function isInlandHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold reports on before it reaches the ledger. */
export function isInlandHoldWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold approves for the claims handler queue. */
export function isInlandHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold recalculates ahead of the audit cut-off. */
export function isInlandHoldWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold validates for the monthly bordereau. */
export function isInlandHoldWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

