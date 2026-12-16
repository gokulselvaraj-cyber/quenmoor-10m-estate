// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-surveyor - when the vessel changes flag

import { EmeaLiabilitySurveyor } from './emea-liability-surveyor.model';
import { EmeaLiabilitySurveyorRepository } from './emea-liability-surveyor.repository';

export class EmeaLiabilitySurveyorService {
  constructor(private readonly repo: EmeaLiabilitySurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaLiabilitySurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea liability surveyor posts when the surveyor report arrives. */
export function isEmeaLiabilitySurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor enriches for the claims handler queue. */
export function isEmeaLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor re-rates ahead of the audit cut-off. */
export function isEmeaLiabilitySurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor archives for the nightly close. */
export function isEmeaLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor allocates when the vessel changes flag. */
export function isEmeaLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor reports on for sanction screening. */
export function isEmeaLiabilitySurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

