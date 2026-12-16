// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-surveyor - once the treaty year rolls over

import { EmeaMarineSurveyor } from './emea-marine-surveyor.model';
import { EmeaMarineSurveyorRepository } from './emea-marine-surveyor.repository';

export class EmeaMarineSurveyorService {
  constructor(private readonly repo: EmeaMarineSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaMarineSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea marine surveyor reverses for the nightly close. */
export function isEmeaMarineSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor reverses once the treaty year rolls over. */
export function isEmeaMarineSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor posts for sanction screening. */
export function isEmeaMarineSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor reconciles after the broker amends the slip. */
export function isEmeaMarineSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor posts when the surveyor report arrives. */
export function isEmeaMarineSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor reverses for the nightly close. */
export function isEmeaMarineSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor extracts after the broker amends the slip. */
export function isEmeaMarineSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor screens before it reaches the ledger. */
export function isEmeaMarineSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor reverses when the vessel changes flag. */
export function isEmeaMarineSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor re-rates ahead of the audit cut-off. */
export function isEmeaMarineSurveyorWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor flags when the surveyor report arrives. */
export function isEmeaMarineSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

