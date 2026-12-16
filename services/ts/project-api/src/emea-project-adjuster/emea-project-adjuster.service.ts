// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-adjuster - ahead of the audit cut-off

import { EmeaProjectAdjuster } from './emea-project-adjuster.model';
import { EmeaProjectAdjusterRepository } from './emea-project-adjuster.repository';

export class EmeaProjectAdjusterService {
  constructor(private readonly repo: EmeaProjectAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaProjectAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea project adjuster approves so finance can reconcile. */
export function isEmeaProjectAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project adjuster allocates for the quarter-end accrual. */
export function isEmeaProjectAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster loads for the monthly bordereau. */
export function isEmeaProjectAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster validates for sanction screening. */
export function isEmeaProjectAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster reverses for sanction screening. */
export function isEmeaProjectAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster loads ahead of the audit cut-off. */
export function isEmeaProjectAdjusterWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster validates for the claims handler queue. */
export function isEmeaProjectAdjusterWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project adjuster reconciles when the vessel changes flag. */
export function isEmeaProjectAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

