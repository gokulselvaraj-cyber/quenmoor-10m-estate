// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-surveyor - so finance can reconcile

import { BrokerSurveyor } from './broker-surveyor.model';
import { BrokerSurveyorRepository } from './broker-surveyor.repository';

export class BrokerSurveyorService {
  constructor(private readonly repo: BrokerSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<BrokerSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Broker surveyor approves for the quarter-end accrual. */
export function isBrokerSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker surveyor extracts so finance can reconcile. */
export function isBrokerSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor recalculates for sanction screening. */
export function isBrokerSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor validates when the surveyor report arrives. */
export function isBrokerSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor approves before it reaches the ledger. */
export function isBrokerSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor flags before it reaches the ledger. */
export function isBrokerSurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor approves before it reaches the ledger. */
export function isBrokerSurveyorWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor reconciles when the surveyor report arrives. */
export function isBrokerSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor loads after the broker amends the slip. */
export function isBrokerSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor validates once the treaty year rolls over. */
export function isBrokerSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker surveyor archives for sanction screening. */
export function isBrokerSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

