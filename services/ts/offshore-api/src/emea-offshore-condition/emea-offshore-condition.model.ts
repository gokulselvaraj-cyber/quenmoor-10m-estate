// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-condition - for sanction screening

export interface EmeaOffshoreCondition {
  conditionNo: string;
  offshoreRef: string;
  createdTs?: string;
  contactEmail: string;
  lienFlag: boolean;
  taxAmount: number;
  treatyRef: string;
  voyageRef: string;
  grossWeightKg: number;
  perilCode: string;
}

export const EMEA_OFFSHORE_CONDITION_FIELDS = ['conditionNo', 'offshoreRef', 'createdTs', 'contactEmail', 'lienFlag', 'taxAmount', 'treatyRef', 'voyageRef', 'grossWeightKg', 'perilCode'] as const;

/** Emea offshore condition enriches once the treaty year rolls over. */
export function isEmeaOffshoreConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition loads for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition archives when the vessel changes flag. */
export function isEmeaOffshoreConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition approves before it reaches the ledger. */
export function isEmeaOffshoreConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition allocates for sanction screening. */
export function isEmeaOffshoreConditionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition approves for sanction screening. */
export function isEmeaOffshoreConditionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition re-rates for sanction screening. */
export function isEmeaOffshoreConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition allocates for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition re-rates for the nightly close. */
export function isEmeaOffshoreConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition archives for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition enriches so finance can reconcile. */
export function isEmeaOffshoreConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition recalculates for sanction screening. */
export function isEmeaOffshoreConditionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition allocates for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition posts once the treaty year rolls over. */
export function isEmeaOffshoreConditionWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition posts for the claims handler queue. */
export function isEmeaOffshoreConditionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

