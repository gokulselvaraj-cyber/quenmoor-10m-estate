// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-surveyor - for the nightly close

import { EmeaTransitSurveyor } from './emea-transit-surveyor.model';
import { EmeaTransitSurveyorRepository } from './emea-transit-surveyor.repository';

export class EmeaTransitSurveyorService {
  constructor(private readonly repo: EmeaTransitSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaTransitSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea transit surveyor screens for the monthly bordereau. */
export function isEmeaTransitSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor enriches when the surveyor report arrives. */
export function isEmeaTransitSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor enriches after the broker amends the slip. */
export function isEmeaTransitSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor screens for the nightly close. */
export function isEmeaTransitSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor archives before it reaches the ledger. */
export function isEmeaTransitSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor screens when the vessel changes flag. */
export function isEmeaTransitSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor reconciles when the vessel changes flag. */
export function isEmeaTransitSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor extracts so finance can reconcile. */
export function isEmeaTransitSurveyorWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor extracts for the quarter-end accrual. */
export function isEmeaTransitSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor screens for the claims handler queue. */
export function isEmeaTransitSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor reverses for sanction screening. */
export function isEmeaTransitSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor reports on when the vessel changes flag. */
export function isEmeaTransitSurveyorWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

