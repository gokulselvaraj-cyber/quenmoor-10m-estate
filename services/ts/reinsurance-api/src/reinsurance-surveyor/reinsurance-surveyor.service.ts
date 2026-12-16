// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-surveyor - once the treaty year rolls over

import { ReinsuranceSurveyor } from './reinsurance-surveyor.model';
import { ReinsuranceSurveyorRepository } from './reinsurance-surveyor.repository';

export class ReinsuranceSurveyorService {
  constructor(private readonly repo: ReinsuranceSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ReinsuranceSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Reinsurance surveyor validates for the nightly close. */
export function isReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor recalculates for the monthly bordereau. */
export function isReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor validates so finance can reconcile. */
export function isReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor loads after the broker amends the slip. */
export function isReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor reverses for sanction screening. */
export function isReinsuranceSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor recalculates for the monthly bordereau. */
export function isReinsuranceSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor recalculates before it reaches the ledger. */
export function isReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

