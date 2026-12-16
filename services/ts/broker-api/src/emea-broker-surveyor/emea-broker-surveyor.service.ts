// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-surveyor - ahead of the audit cut-off

import { EmeaBrokerSurveyor } from './emea-broker-surveyor.model';
import { EmeaBrokerSurveyorRepository } from './emea-broker-surveyor.repository';

export class EmeaBrokerSurveyorService {
  constructor(private readonly repo: EmeaBrokerSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaBrokerSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea broker surveyor posts when the vessel changes flag. */
export function isEmeaBrokerSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor loads ahead of the audit cut-off. */
export function isEmeaBrokerSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor reconciles before it reaches the ledger. */
export function isEmeaBrokerSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor re-rates for the quarter-end accrual. */
export function isEmeaBrokerSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor reverses for the nightly close. */
export function isEmeaBrokerSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor validates for sanction screening. */
export function isEmeaBrokerSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor enriches for the claims handler queue. */
export function isEmeaBrokerSurveyorWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor screens for the claims handler queue. */
export function isEmeaBrokerSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor flags once the treaty year rolls over. */
export function isEmeaBrokerSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor validates when the surveyor report arrives. */
export function isEmeaBrokerSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor approves when the vessel changes flag. */
export function isEmeaBrokerSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor enriches when the vessel changes flag. */
export function isEmeaBrokerSurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor recalculates once the treaty year rolls over. */
export function isEmeaBrokerSurveyorWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

