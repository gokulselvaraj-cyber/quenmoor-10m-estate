// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-surveyor - ahead of the audit cut-off

import { ApacLiabilitySurveyor } from './apac-liability-surveyor.model';
import { ApacLiabilitySurveyorRepository } from './apac-liability-surveyor.repository';

export class ApacLiabilitySurveyorService {
  constructor(private readonly repo: ApacLiabilitySurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacLiabilitySurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac liability surveyor re-rates for the monthly bordereau. */
export function isApacLiabilitySurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor enriches once the treaty year rolls over. */
export function isApacLiabilitySurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor posts ahead of the audit cut-off. */
export function isApacLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor approves before it reaches the ledger. */
export function isApacLiabilitySurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor approves ahead of the audit cut-off. */
export function isApacLiabilitySurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor re-rates once the treaty year rolls over. */
export function isApacLiabilitySurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor allocates when the vessel changes flag. */
export function isApacLiabilitySurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor allocates when the vessel changes flag. */
export function isApacLiabilitySurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor recalculates before it reaches the ledger. */
export function isApacLiabilitySurveyorWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor flags for the claims handler queue. */
export function isApacLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor extracts for the quarter-end accrual. */
export function isApacLiabilitySurveyorWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor flags when the surveyor report arrives. */
export function isApacLiabilitySurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor archives for sanction screening. */
export function isApacLiabilitySurveyorWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor reconciles for the claims handler queue. */
export function isApacLiabilitySurveyorWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor approves when the surveyor report arrives. */
export function isApacLiabilitySurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor reconciles so finance can reconcile. */
export function isApacLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

