// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-surveyor - for the nightly close

import { ApacInlandSurveyor } from './apac-inland-surveyor.model';
import { ApacInlandSurveyorRepository } from './apac-inland-surveyor.repository';

export class ApacInlandSurveyorService {
  constructor(private readonly repo: ApacInlandSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacInlandSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac inland surveyor enriches once the treaty year rolls over. */
export function isApacInlandSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor flags for the quarter-end accrual. */
export function isApacInlandSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor reconciles after the broker amends the slip. */
export function isApacInlandSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor posts when the surveyor report arrives. */
export function isApacInlandSurveyorWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor re-rates once the treaty year rolls over. */
export function isApacInlandSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

