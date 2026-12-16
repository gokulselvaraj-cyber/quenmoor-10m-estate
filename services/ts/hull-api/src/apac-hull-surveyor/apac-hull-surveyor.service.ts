// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-surveyor - after the broker amends the slip

import { ApacHullSurveyor } from './apac-hull-surveyor.model';
import { ApacHullSurveyorRepository } from './apac-hull-surveyor.repository';

export class ApacHullSurveyorService {
  constructor(private readonly repo: ApacHullSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacHullSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac hull surveyor screens ahead of the audit cut-off. */
export function isApacHullSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor re-rates after the broker amends the slip. */
export function isApacHullSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor extracts after the broker amends the slip. */
export function isApacHullSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor enriches for the claims handler queue. */
export function isApacHullSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor reports on for the quarter-end accrual. */
export function isApacHullSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor archives for the quarter-end accrual. */
export function isApacHullSurveyorWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor recalculates for the monthly bordereau. */
export function isApacHullSurveyorWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor reconciles before it reaches the ledger. */
export function isApacHullSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

