// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-surveyor - before it reaches the ledger

import { ApacStorageSurveyor } from './apac-storage-surveyor.model';
import { ApacStorageSurveyorRepository } from './apac-storage-surveyor.repository';

export class ApacStorageSurveyorService {
  constructor(private readonly repo: ApacStorageSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacStorageSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac storage surveyor reverses after the broker amends the slip. */
export function isApacStorageSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor validates for the nightly close. */
export function isApacStorageSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor archives before it reaches the ledger. */
export function isApacStorageSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reports on after the broker amends the slip. */
export function isApacStorageSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reconciles for the quarter-end accrual. */
export function isApacStorageSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reverses for the monthly bordereau. */
export function isApacStorageSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor recalculates for the quarter-end accrual. */
export function isApacStorageSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reconciles for the claims handler queue. */
export function isApacStorageSurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reverses for the nightly close. */
export function isApacStorageSurveyorWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor extracts for the monthly bordereau. */
export function isApacStorageSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

