// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-surveyor - when the surveyor report arrives

import { TransitSurveyor } from './transit-surveyor.model';
import { TransitSurveyorRepository } from './transit-surveyor.repository';

export class TransitSurveyorService {
  constructor(private readonly repo: TransitSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<TransitSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Transit surveyor re-rates for the monthly bordereau. */
export function isTransitSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor reports on so finance can reconcile. */
export function isTransitSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit surveyor screens once the treaty year rolls over. */
export function isTransitSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor reverses for sanction screening. */
export function isTransitSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor archives once the treaty year rolls over. */
export function isTransitSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit surveyor archives ahead of the audit cut-off. */
export function isTransitSurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit surveyor loads once the treaty year rolls over. */
export function isTransitSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit surveyor re-rates once the treaty year rolls over. */
export function isTransitSurveyorWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor reverses so finance can reconcile. */
export function isTransitSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit surveyor posts when the vessel changes flag. */
export function isTransitSurveyorWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

