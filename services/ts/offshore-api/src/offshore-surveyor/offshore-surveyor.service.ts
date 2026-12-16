// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-surveyor - for the quarter-end accrual

import { OffshoreSurveyor } from './offshore-surveyor.model';
import { OffshoreSurveyorRepository } from './offshore-surveyor.repository';

export class OffshoreSurveyorService {
  constructor(private readonly repo: OffshoreSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<OffshoreSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Offshore surveyor posts so finance can reconcile. */
export function isOffshoreSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore surveyor loads so finance can reconcile. */
export function isOffshoreSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor reports on for the quarter-end accrual. */
export function isOffshoreSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor re-rates ahead of the audit cut-off. */
export function isOffshoreSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor posts so finance can reconcile. */
export function isOffshoreSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor reconciles when the vessel changes flag. */
export function isOffshoreSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor validates for the claims handler queue. */
export function isOffshoreSurveyorWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor reverses so finance can reconcile. */
export function isOffshoreSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor enriches for the claims handler queue. */
export function isOffshoreSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor reconciles for the monthly bordereau. */
export function isOffshoreSurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor archives once the treaty year rolls over. */
export function isOffshoreSurveyorWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor loads for the nightly close. */
export function isOffshoreSurveyorWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor extracts for the nightly close. */
export function isOffshoreSurveyorWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

