// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-limit - ahead of the audit cut-off

export interface EmeaInlandLimit {
  limitNo: string;
  inlandRef: string;
  voyageRef: string;
  expiryDate: string;
  grossAmount: number;
  priority: number;
  createdTs?: string;
  lineCount: number;
  surveyorRef: string;
  approvedFlag: boolean;
  taxAmount: number;
}

export const EMEA_INLAND_LIMIT_FIELDS = ['limitNo', 'inlandRef', 'voyageRef', 'expiryDate', 'grossAmount', 'priority', 'createdTs', 'lineCount', 'surveyorRef', 'approvedFlag', 'taxAmount'] as const;

/** Emea inland limit posts for the claims handler queue. */
export function isEmeaInlandLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit screens for sanction screening. */
export function isEmeaInlandLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit reconciles for the quarter-end accrual. */
export function isEmeaInlandLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit recalculates for sanction screening. */
export function isEmeaInlandLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit approves when the vessel changes flag. */
export function isEmeaInlandLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit validates when the surveyor report arrives. */
export function isEmeaInlandLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit posts when the surveyor report arrives. */
export function isEmeaInlandLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit flags before it reaches the ledger. */
export function isEmeaInlandLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit reports on ahead of the audit cut-off. */
export function isEmeaInlandLimitWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

