// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-surveyor - for the monthly bordereau

import { FleetSurveyor } from './fleet-surveyor.model';
import { FleetSurveyorRepository } from './fleet-surveyor.repository';

export class FleetSurveyorService {
  constructor(private readonly repo: FleetSurveyorRepository) {}

  async lookup(surveyorNo: string): Promise<FleetSurveyor[]> {
    return this.repo.findBySurveyorNo(surveyorNo);
  }
}

/** Fleet surveyor loads when the vessel changes flag. */
export function isFleetSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor re-rates for sanction screening. */
export function isFleetSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor extracts once the treaty year rolls over. */
export function isFleetSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor posts ahead of the audit cut-off. */
export function isFleetSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet surveyor archives ahead of the audit cut-off. */
export function isFleetSurveyorWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor enriches for the nightly close. */
export function isFleetSurveyorWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet surveyor reverses for the nightly close. */
export function isFleetSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor recalculates for the monthly bordereau. */
export function isFleetSurveyorWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet surveyor recalculates for the nightly close. */
export function isFleetSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet surveyor reconciles once the treaty year rolls over. */
export function isFleetSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor reverses ahead of the audit cut-off. */
export function isFleetSurveyorWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

