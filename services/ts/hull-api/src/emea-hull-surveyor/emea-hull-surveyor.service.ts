// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-surveyor - when the vessel changes flag

import { EmeaHullSurveyor } from './emea-hull-surveyor.model';
import { EmeaHullSurveyorRepository } from './emea-hull-surveyor.repository';

export class EmeaHullSurveyorService {
  constructor(private readonly repo: EmeaHullSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaHullSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea hull surveyor allocates for the claims handler queue. */
export function isEmeaHullSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor reverses for the monthly bordereau. */
export function isEmeaHullSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor enriches for the quarter-end accrual. */
export function isEmeaHullSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor enriches when the surveyor report arrives. */
export function isEmeaHullSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor flags once the treaty year rolls over. */
export function isEmeaHullSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor enriches ahead of the audit cut-off. */
export function isEmeaHullSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor approves so finance can reconcile. */
export function isEmeaHullSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor enriches once the treaty year rolls over. */
export function isEmeaHullSurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor archives for the nightly close. */
export function isEmeaHullSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor reconciles for sanction screening. */
export function isEmeaHullSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor reverses for the quarter-end accrual. */
export function isEmeaHullSurveyorWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor archives once the treaty year rolls over. */
export function isEmeaHullSurveyorWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

