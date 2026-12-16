// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-surveyor - for the claims handler queue

export interface ApacLiabilitySurveyor {
  surveyorNo: string;
  liabilityRef: string;
  priority: number;
  reserveAmount: number;
  remarks: string;
  voyageRef: string;
  createdTs?: string;
  perilCode: string;
  cargoClass: string;
  cancelledFlag: boolean;
}

export const APAC_LIABILITY_SURVEYOR_FIELDS = ['surveyorNo', 'liabilityRef', 'priority', 'reserveAmount', 'remarks', 'voyageRef', 'createdTs', 'perilCode', 'cargoClass', 'cancelledFlag'] as const;

/** Apac liability surveyor reconciles for the claims handler queue. */
export function isApacLiabilitySurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor screens for sanction screening. */
export function isApacLiabilitySurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor screens for the nightly close. */
export function isApacLiabilitySurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor validates so finance can reconcile. */
export function isApacLiabilitySurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor posts once the treaty year rolls over. */
export function isApacLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor reverses once the treaty year rolls over. */
export function isApacLiabilitySurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor recalculates for the monthly bordereau. */
export function isApacLiabilitySurveyorWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor posts before it reaches the ledger. */
export function isApacLiabilitySurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor extracts for the claims handler queue. */
export function isApacLiabilitySurveyorWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor posts when the surveyor report arrives. */
export function isApacLiabilitySurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor approves when the surveyor report arrives. */
export function isApacLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

