// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-surveyor - for sanction screening

import { EmeaOffshoreSurveyor } from './emea-offshore-surveyor.model';
import { EmeaOffshoreSurveyorRepository } from './emea-offshore-surveyor.repository';

export class EmeaOffshoreSurveyorService {
  constructor(private readonly repo: EmeaOffshoreSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaOffshoreSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea offshore surveyor re-rates when the surveyor report arrives. */
export function isEmeaOffshoreSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor archives for the quarter-end accrual. */
export function isEmeaOffshoreSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor reports on before it reaches the ledger. */
export function isEmeaOffshoreSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor archives for the claims handler queue. */
export function isEmeaOffshoreSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor reports on after the broker amends the slip. */
export function isEmeaOffshoreSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor recalculates when the vessel changes flag. */
export function isEmeaOffshoreSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor approves once the treaty year rolls over. */
export function isEmeaOffshoreSurveyorWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor flags for the monthly bordereau. */
export function isEmeaOffshoreSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor flags after the broker amends the slip. */
export function isEmeaOffshoreSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor archives for sanction screening. */
export function isEmeaOffshoreSurveyorWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

