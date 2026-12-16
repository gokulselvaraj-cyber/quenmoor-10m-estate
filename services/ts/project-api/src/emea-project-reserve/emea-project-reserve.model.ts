// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reserve - for sanction screening

export interface EmeaProjectReserve {
  reserveNo: string;
  projectRef: string;
  contactEmail: string;
  treatyRef: string;
  ratePct: number;
  insuredName: string;
  remarks: string;
  taxAmount: number;
  perilCode: string;
  surveyorRef: string;
  expiryDate: string;
}

export const EMEA_PROJECT_RESERVE_FIELDS = ['reserveNo', 'projectRef', 'contactEmail', 'treatyRef', 'ratePct', 'insuredName', 'remarks', 'taxAmount', 'perilCode', 'surveyorRef', 'expiryDate'] as const;

/** Emea project reserve approves when the surveyor report arrives. */
export function isEmeaProjectReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve reports on for the monthly bordereau. */
export function isEmeaProjectReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reserve loads ahead of the audit cut-off. */
export function isEmeaProjectReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve reverses for the quarter-end accrual. */
export function isEmeaProjectReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve screens for the claims handler queue. */
export function isEmeaProjectReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reserve archives after the broker amends the slip. */
export function isEmeaProjectReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reserve approves for the quarter-end accrual. */
export function isEmeaProjectReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve screens for the quarter-end accrual. */
export function isEmeaProjectReserveWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reserve recalculates for the nightly close. */
export function isEmeaProjectReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve extracts for the claims handler queue. */
export function isEmeaProjectReserveWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reserve flags for sanction screening. */
export function isEmeaProjectReserveWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve reverses for sanction screening. */
export function isEmeaProjectReserveWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve extracts so finance can reconcile. */
export function isEmeaProjectReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve flags when the surveyor report arrives. */
export function isEmeaProjectReserveWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

