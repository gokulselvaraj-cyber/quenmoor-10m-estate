// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-surveyor - so finance can reconcile

import { InlandSurveyor } from './inland-surveyor.model';
import { InlandSurveyorRepository } from './inland-surveyor.repository';

export class InlandSurveyorService {
  constructor(private readonly repo: InlandSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<InlandSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Inland surveyor screens after the broker amends the slip. */
export function isInlandSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor reconciles when the vessel changes flag. */
export function isInlandSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor reverses once the treaty year rolls over. */
export function isInlandSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor reconciles when the vessel changes flag. */
export function isInlandSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor flags for sanction screening. */
export function isInlandSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

