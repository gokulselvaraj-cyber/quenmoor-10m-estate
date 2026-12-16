// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-retrocession - when the vessel changes flag

import { EmeaProjectRetrocession } from './emea-project-retrocession.model';
import { EmeaProjectRetrocessionRepository } from './emea-project-retrocession.repository';

export class EmeaProjectRetrocessionService {
  constructor(private readonly repo: EmeaProjectRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaProjectRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea project retrocession reports on for the nightly close. */
export function isEmeaProjectRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession re-rates for the nightly close. */
export function isEmeaProjectRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession allocates when the surveyor report arrives. */
export function isEmeaProjectRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession loads for sanction screening. */
export function isEmeaProjectRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project retrocession recalculates for the monthly bordereau. */
export function isEmeaProjectRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession loads for the monthly bordereau. */
export function isEmeaProjectRetrocessionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession reports on for sanction screening. */
export function isEmeaProjectRetrocessionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project retrocession enriches after the broker amends the slip. */
export function isEmeaProjectRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession re-rates for sanction screening. */
export function isEmeaProjectRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

