// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-surveyor - after the broker amends the slip

import { EmeaProjectSurveyor } from './emea-project-surveyor.model';
import { EmeaProjectSurveyorRepository } from './emea-project-surveyor.repository';

export class EmeaProjectSurveyorService {
  constructor(private readonly repo: EmeaProjectSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaProjectSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea project surveyor screens when the surveyor report arrives. */
export function isEmeaProjectSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor loads so finance can reconcile. */
export function isEmeaProjectSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reconciles ahead of the audit cut-off. */
export function isEmeaProjectSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor allocates when the vessel changes flag. */
export function isEmeaProjectSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor approves when the surveyor report arrives. */
export function isEmeaProjectSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor extracts for sanction screening. */
export function isEmeaProjectSurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reconciles after the broker amends the slip. */
export function isEmeaProjectSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor re-rates for the quarter-end accrual. */
export function isEmeaProjectSurveyorWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

