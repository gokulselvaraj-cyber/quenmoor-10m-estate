// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-surveyor - for the monthly bordereau

import { ApacReinsuranceSurveyor } from './apac-reinsurance-surveyor.model';
import { ApacReinsuranceSurveyorRepository } from './apac-reinsurance-surveyor.repository';

export class ApacReinsuranceSurveyorService {
  constructor(private readonly repo: ApacReinsuranceSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacReinsuranceSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac reinsurance surveyor allocates so finance can reconcile. */
export function isApacReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor extracts for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor allocates ahead of the audit cut-off. */
export function isApacReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor reports on for the nightly close. */
export function isApacReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor reconciles before it reaches the ledger. */
export function isApacReinsuranceSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor posts when the surveyor report arrives. */
export function isApacReinsuranceSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor posts for the claims handler queue. */
export function isApacReinsuranceSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor reverses for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor validates when the vessel changes flag. */
export function isApacReinsuranceSurveyorWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor screens after the broker amends the slip. */
export function isApacReinsuranceSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor re-rates after the broker amends the slip. */
export function isApacReinsuranceSurveyorWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor flags for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor archives for the claims handler queue. */
export function isApacReinsuranceSurveyorWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor reconciles for the claims handler queue. */
export function isApacReinsuranceSurveyorWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

