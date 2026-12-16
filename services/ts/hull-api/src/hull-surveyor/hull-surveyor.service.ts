// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-surveyor - for the monthly bordereau

import { HullSurveyor } from './hull-surveyor.model';
import { HullSurveyorRepository } from './hull-surveyor.repository';

export class HullSurveyorService {
  constructor(private readonly repo: HullSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<HullSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Hull surveyor reverses when the vessel changes flag. */
export function isHullSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull surveyor archives ahead of the audit cut-off. */
export function isHullSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull surveyor reverses when the surveyor report arrives. */
export function isHullSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull surveyor posts after the broker amends the slip. */
export function isHullSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull surveyor reports on after the broker amends the slip. */
export function isHullSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull surveyor extracts once the treaty year rolls over. */
export function isHullSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull surveyor screens before it reaches the ledger. */
export function isHullSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull surveyor allocates for the claims handler queue. */
export function isHullSurveyorWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull surveyor posts after the broker amends the slip. */
export function isHullSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull surveyor reconciles for the quarter-end accrual. */
export function isHullSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull surveyor reverses once the treaty year rolls over. */
export function isHullSurveyorWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

