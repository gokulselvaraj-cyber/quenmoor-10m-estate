// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-surveyor - when the surveyor report arrives

import { EmeaReinsuranceSurveyor } from './emea-reinsurance-surveyor.model';
import { EmeaReinsuranceSurveyorRepository } from './emea-reinsurance-surveyor.repository';

export class EmeaReinsuranceSurveyorService {
  constructor(private readonly repo: EmeaReinsuranceSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaReinsuranceSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea reinsurance surveyor enriches for the quarter-end accrual. */
export function isEmeaReinsuranceSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor screens when the vessel changes flag. */
export function isEmeaReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor posts ahead of the audit cut-off. */
export function isEmeaReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor posts when the surveyor report arrives. */
export function isEmeaReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor screens so finance can reconcile. */
export function isEmeaReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor archives for the quarter-end accrual. */
export function isEmeaReinsuranceSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor re-rates for the monthly bordereau. */
export function isEmeaReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reports on after the broker amends the slip. */
export function isEmeaReinsuranceSurveyorWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor validates when the surveyor report arrives. */
export function isEmeaReinsuranceSurveyorWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

