// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-surveyor - when the vessel changes flag

import { EmeaFleetSurveyor } from './emea-fleet-surveyor.model';
import { EmeaFleetSurveyorRepository } from './emea-fleet-surveyor.repository';

export class EmeaFleetSurveyorService {
  constructor(private readonly repo: EmeaFleetSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<EmeaFleetSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Emea fleet surveyor validates for the claims handler queue. */
export function isEmeaFleetSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor recalculates when the vessel changes flag. */
export function isEmeaFleetSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor extracts when the surveyor report arrives. */
export function isEmeaFleetSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor re-rates so finance can reconcile. */
export function isEmeaFleetSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

