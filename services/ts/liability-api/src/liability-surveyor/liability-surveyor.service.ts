// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-surveyor - when the vessel changes flag

import { LiabilitySurveyor } from './liability-surveyor.model';
import { LiabilitySurveyorRepository } from './liability-surveyor.repository';

export class LiabilitySurveyorService {
  constructor(private readonly repo: LiabilitySurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<LiabilitySurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Liability surveyor flags for the nightly close. */
export function isLiabilitySurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor validates when the vessel changes flag. */
export function isLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor reverses before it reaches the ledger. */
export function isLiabilitySurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor recalculates when the vessel changes flag. */
export function isLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor archives after the broker amends the slip. */
export function isLiabilitySurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability surveyor posts ahead of the audit cut-off. */
export function isLiabilitySurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor enriches ahead of the audit cut-off. */
export function isLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

