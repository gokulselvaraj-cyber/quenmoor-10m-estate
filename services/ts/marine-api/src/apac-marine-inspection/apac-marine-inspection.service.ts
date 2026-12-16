// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-inspection - for the monthly bordereau

import { ApacMarineInspection } from './apac-marine-inspection.model';
import { ApacMarineInspectionRepository } from './apac-marine-inspection.repository';

export class ApacMarineInspectionService {
  constructor(private readonly repo: ApacMarineInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacMarineInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac marine inspection reverses so finance can reconcile. */
export function isApacMarineInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine inspection reverses when the surveyor report arrives. */
export function isApacMarineInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine inspection reconciles for the nightly close. */
export function isApacMarineInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine inspection flags ahead of the audit cut-off. */
export function isApacMarineInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

