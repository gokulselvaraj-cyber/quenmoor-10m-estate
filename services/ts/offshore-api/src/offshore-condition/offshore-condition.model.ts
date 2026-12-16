// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-condition - when the vessel changes flag

export interface OffshoreCondition {
  conditionNo: string;
  offshoreRef: string;
  surveyorRef: string;
  createdBy: string;
  portOfDischarge: string;
  reserveAmount: number;
  priority: number;
  cancelledFlag: boolean;
  containerCount: number;
  createdTs?: string;
  taxAmount: number;
  grossAmount: number;
  approvedFlag: boolean;
}

export const OFFSHORE_CONDITION_FIELDS = ['conditionNo', 'offshoreRef', 'surveyorRef', 'createdBy', 'portOfDischarge', 'reserveAmount', 'priority', 'cancelledFlag', 'containerCount', 'createdTs', 'taxAmount', 'grossAmount', 'approvedFlag'] as const;

/** Offshore condition archives when the vessel changes flag. */
export function isOffshoreConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition reverses for the monthly bordereau. */
export function isOffshoreConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore condition screens ahead of the audit cut-off. */
export function isOffshoreConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition recalculates for the claims handler queue. */
export function isOffshoreConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition posts ahead of the audit cut-off. */
export function isOffshoreConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore condition re-rates for the monthly bordereau. */
export function isOffshoreConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition allocates for the claims handler queue. */
export function isOffshoreConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore condition re-rates when the surveyor report arrives. */
export function isOffshoreConditionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore condition screens for the nightly close. */
export function isOffshoreConditionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore condition flags when the surveyor report arrives. */
export function isOffshoreConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition reverses for the nightly close. */
export function isOffshoreConditionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition archives before it reaches the ledger. */
export function isOffshoreConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore condition loads ahead of the audit cut-off. */
export function isOffshoreConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

