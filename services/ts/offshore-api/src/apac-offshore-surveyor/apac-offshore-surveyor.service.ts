// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-surveyor - for the claims handler queue

import { ApacOffshoreSurveyor } from './apac-offshore-surveyor.model';
import { ApacOffshoreSurveyorRepository } from './apac-offshore-surveyor.repository';

export class ApacOffshoreSurveyorService {
  constructor(private readonly repo: ApacOffshoreSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacOffshoreSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac offshore surveyor allocates when the surveyor report arrives. */
export function isApacOffshoreSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor archives so finance can reconcile. */
export function isApacOffshoreSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor flags for the quarter-end accrual. */
export function isApacOffshoreSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor recalculates for sanction screening. */
export function isApacOffshoreSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor reconciles so finance can reconcile. */
export function isApacOffshoreSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor archives for sanction screening. */
export function isApacOffshoreSurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor validates for sanction screening. */
export function isApacOffshoreSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

