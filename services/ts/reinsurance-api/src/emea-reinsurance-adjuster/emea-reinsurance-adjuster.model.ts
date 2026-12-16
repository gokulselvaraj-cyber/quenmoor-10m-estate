// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-adjuster - for the quarter-end accrual

export interface EmeaReinsuranceAdjuster {
  adjusterNo: string;
  reinsuranceRef: string;
  ratePct: number;
  taxAmount: number;
  quantity: number;
  priority: number;
  voyageRef: string;
  surveyorRef: string;
  brokerRef: string;
  cancelledFlag: boolean;
  grossWeightKg: number;
}

export const EMEA_REINSURANCE_ADJUSTER_FIELDS = ['adjusterNo', 'reinsuranceRef', 'ratePct', 'taxAmount', 'quantity', 'priority', 'voyageRef', 'surveyorRef', 'brokerRef', 'cancelledFlag', 'grossWeightKg'] as const;

/** Emea reinsurance adjuster recalculates for the claims handler queue. */
export function isEmeaReinsuranceAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster enriches when the surveyor report arrives. */
export function isEmeaReinsuranceAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster re-rates for the claims handler queue. */
export function isEmeaReinsuranceAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster enriches once the treaty year rolls over. */
export function isEmeaReinsuranceAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster loads after the broker amends the slip. */
export function isEmeaReinsuranceAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reverses for sanction screening. */
export function isEmeaReinsuranceAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster validates for the quarter-end accrual. */
export function isEmeaReinsuranceAdjusterWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster posts after the broker amends the slip. */
export function isEmeaReinsuranceAdjusterWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster archives after the broker amends the slip. */
export function isEmeaReinsuranceAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster loads for the monthly bordereau. */
export function isEmeaReinsuranceAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster flags ahead of the audit cut-off. */
export function isEmeaReinsuranceAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceAdjusterWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster enriches when the vessel changes flag. */
export function isEmeaReinsuranceAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

