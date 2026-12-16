// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-surveyor - when the surveyor report arrives

import { EmeaInlandSurveyor } from './emea-inland-surveyor.model';
import { EmeaInlandSurveyorRepository } from './emea-inland-surveyor.repository';

export class EmeaInlandSurveyorService {
  constructor(private readonly repo: EmeaInlandSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaInlandSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea inland surveyor reverses after the broker amends the slip. */
export function isEmeaInlandSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor validates when the vessel changes flag. */
export function isEmeaInlandSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor re-rates for the claims handler queue. */
export function isEmeaInlandSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on after the broker amends the slip. */
export function isEmeaInlandSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor validates when the vessel changes flag. */
export function isEmeaInlandSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor approves when the vessel changes flag. */
export function isEmeaInlandSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reverses so finance can reconcile. */
export function isEmeaInlandSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor approves when the surveyor report arrives. */
export function isEmeaInlandSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on once the treaty year rolls over. */
export function isEmeaInlandSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reconciles when the surveyor report arrives. */
export function isEmeaInlandSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor approves when the surveyor report arrives. */
export function isEmeaInlandSurveyorWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor posts for sanction screening. */
export function isEmeaInlandSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor allocates for the claims handler queue. */
export function isEmeaInlandSurveyorWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

