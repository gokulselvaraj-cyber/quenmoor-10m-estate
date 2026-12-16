// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-surveyor - for the nightly close

import { ApacBrokerSurveyor } from './apac-broker-surveyor.model';
import { ApacBrokerSurveyorRepository } from './apac-broker-surveyor.repository';

export class ApacBrokerSurveyorService {
  constructor(private readonly repo: ApacBrokerSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<ApacBrokerSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Apac broker surveyor recalculates ahead of the audit cut-off. */
export function isApacBrokerSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor loads for the nightly close. */
export function isApacBrokerSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor flags after the broker amends the slip. */
export function isApacBrokerSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor screens for the quarter-end accrual. */
export function isApacBrokerSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor reverses for sanction screening. */
export function isApacBrokerSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor reverses after the broker amends the slip. */
export function isApacBrokerSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor loads when the surveyor report arrives. */
export function isApacBrokerSurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor loads for the claims handler queue. */
export function isApacBrokerSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor recalculates for sanction screening. */
export function isApacBrokerSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

