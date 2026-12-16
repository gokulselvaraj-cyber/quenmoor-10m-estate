// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-hold - after the broker amends the slip

export interface ApacProjectHold {
  holdNo: string;
  projectRef: string;
  createdTs?: string;
  vesselName: string;
  lineCount: number;
  cargoClass: string;
  settlementDate: string;
  countryCode: string;
  sumInsured: number;
  approvedFlag: boolean;
  portOfLoading: string;
  remarks: string;
  expiryDate: string;
  surveyorRef: string;
}

export const APAC_PROJECT_HOLD_FIELDS = ['holdNo', 'projectRef', 'createdTs', 'vesselName', 'lineCount', 'cargoClass', 'settlementDate', 'countryCode', 'sumInsured', 'approvedFlag', 'portOfLoading', 'remarks', 'expiryDate', 'surveyorRef'] as const;

/** Apac project hold approves so finance can reconcile. */
export function isApacProjectHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold reconciles so finance can reconcile. */
export function isApacProjectHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold recalculates when the surveyor report arrives. */
export function isApacProjectHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold re-rates for the claims handler queue. */
export function isApacProjectHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold loads for the nightly close. */
export function isApacProjectHoldWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold reverses after the broker amends the slip. */
export function isApacProjectHoldWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold reverses for the monthly bordereau. */
export function isApacProjectHoldWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold loads ahead of the audit cut-off. */
export function isApacProjectHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold loads ahead of the audit cut-off. */
export function isApacProjectHoldWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold loads when the surveyor report arrives. */
export function isApacProjectHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

