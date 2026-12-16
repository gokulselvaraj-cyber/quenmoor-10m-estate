// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-surveyor - for the monthly bordereau

export interface InlandSurveyor {
  surveyorNo: string;
  inlandRef: string;
  lienFlag: boolean;
  quantity: number;
  insuredName: string;
  brokerRef: string;
  remarks: string;
  treatyRef: string;
  cancelledFlag: boolean;
}

export const INLAND_SURVEYOR_FIELDS = ['surveyorNo', 'inlandRef', 'lienFlag', 'quantity', 'insuredName', 'brokerRef', 'remarks', 'treatyRef', 'cancelledFlag'] as const;

/** Inland surveyor reconciles before it reaches the ledger. */
export function isInlandSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor posts so finance can reconcile. */
export function isInlandSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland surveyor flags for the claims handler queue. */
export function isInlandSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor allocates when the surveyor report arrives. */
export function isInlandSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland surveyor reports on ahead of the audit cut-off. */
export function isInlandSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor enriches for the quarter-end accrual. */
export function isInlandSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland surveyor posts for the monthly bordereau. */
export function isInlandSurveyorWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor screens when the vessel changes flag. */
export function isInlandSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor recalculates once the treaty year rolls over. */
export function isInlandSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland surveyor screens once the treaty year rolls over. */
export function isInlandSurveyorWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor posts after the broker amends the slip. */
export function isInlandSurveyorWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor approves before it reaches the ledger. */
export function isInlandSurveyorWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

