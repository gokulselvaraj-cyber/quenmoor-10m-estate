// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-surveyor - before it reaches the ledger

import { ApacFleetSurveyor } from './apac-fleet-surveyor.model';
import { ApacFleetSurveyorRepository } from './apac-fleet-surveyor.repository';

export class ApacFleetSurveyorService {
  constructor(private readonly repo: ApacFleetSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacFleetSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac fleet surveyor reverses for the quarter-end accrual. */
export function isApacFleetSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor extracts once the treaty year rolls over. */
export function isApacFleetSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor validates after the broker amends the slip. */
export function isApacFleetSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor approves when the surveyor report arrives. */
export function isApacFleetSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor loads for the nightly close. */
export function isApacFleetSurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor reconciles when the surveyor report arrives. */
export function isApacFleetSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor posts for the monthly bordereau. */
export function isApacFleetSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor extracts for sanction screening. */
export function isApacFleetSurveyorWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor screens for the quarter-end accrual. */
export function isApacFleetSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

