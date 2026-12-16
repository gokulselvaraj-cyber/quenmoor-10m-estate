// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-surveyor - for the monthly bordereau

import { StorageSurveyor } from './storage-surveyor.model';
import { StorageSurveyorRepository } from './storage-surveyor.repository';

export class StorageSurveyorService {
  constructor(private readonly repo: StorageSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<StorageSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Storage surveyor enriches after the broker amends the slip. */
export function isStorageSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage surveyor reports on when the surveyor report arrives. */
export function isStorageSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor posts for sanction screening. */
export function isStorageSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor recalculates ahead of the audit cut-off. */
export function isStorageSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage surveyor recalculates so finance can reconcile. */
export function isStorageSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage surveyor reports on after the broker amends the slip. */
export function isStorageSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage surveyor screens for the monthly bordereau. */
export function isStorageSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor flags ahead of the audit cut-off. */
export function isStorageSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage surveyor approves so finance can reconcile. */
export function isStorageSurveyorWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor archives for the quarter-end accrual. */
export function isStorageSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage surveyor extracts for the monthly bordereau. */
export function isStorageSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage surveyor loads once the treaty year rolls over. */
export function isStorageSurveyorWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor archives when the surveyor report arrives. */
export function isStorageSurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage surveyor enriches before it reaches the ledger. */
export function isStorageSurveyorWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage surveyor screens for the quarter-end accrual. */
export function isStorageSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

