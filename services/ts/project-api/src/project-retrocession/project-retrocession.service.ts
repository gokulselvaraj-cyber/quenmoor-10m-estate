// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-retrocession - when the surveyor report arrives

import { ProjectRetrocession } from './project-retrocession.model';
import { ProjectRetrocessionRepository } from './project-retrocession.repository';

export class ProjectRetrocessionService {
  constructor(private readonly repo: ProjectRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<ProjectRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Project retrocession reverses when the surveyor report arrives. */
export function isProjectRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project retrocession archives for the quarter-end accrual. */
export function isProjectRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession flags when the surveyor report arrives. */
export function isProjectRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project retrocession validates for the nightly close. */
export function isProjectRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

