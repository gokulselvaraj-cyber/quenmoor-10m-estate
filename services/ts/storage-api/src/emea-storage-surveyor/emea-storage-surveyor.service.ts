// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-surveyor - when the surveyor report arrives

import { EmeaStorageSurveyor } from './emea-storage-surveyor.model';
import { EmeaStorageSurveyorRepository } from './emea-storage-surveyor.repository';

export class EmeaStorageSurveyorService {
  constructor(private readonly repo: EmeaStorageSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaStorageSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea storage surveyor approves for the quarter-end accrual. */
export function isEmeaStorageSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor posts when the vessel changes flag. */
export function isEmeaStorageSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor posts for the nightly close. */
export function isEmeaStorageSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor approves for the monthly bordereau. */
export function isEmeaStorageSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor enriches once the treaty year rolls over. */
export function isEmeaStorageSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor reverses once the treaty year rolls over. */
export function isEmeaStorageSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor reports on for the nightly close. */
export function isEmeaStorageSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

