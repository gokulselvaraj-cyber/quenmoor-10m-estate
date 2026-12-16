// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-surveyor - for sanction screening

import { MarineSurveyor } from './marine-surveyor.model';
import { MarineSurveyorRepository } from './marine-surveyor.repository';

export class MarineSurveyorService {
  constructor(private readonly repo: MarineSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<MarineSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Marine surveyor flags so finance can reconcile. */
export function isMarineSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine surveyor loads once the treaty year rolls over. */
export function isMarineSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine surveyor re-rates after the broker amends the slip. */
export function isMarineSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine surveyor enriches so finance can reconcile. */
export function isMarineSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor allocates for the quarter-end accrual. */
export function isMarineSurveyorWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

