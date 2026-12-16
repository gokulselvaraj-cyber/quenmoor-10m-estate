// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-excess - before it reaches the ledger

import { ApacInlandExcess } from './apac-inland-excess.model';
import { ApacInlandExcessRepository } from './apac-inland-excess.repository';

export class ApacInlandExcessService {
  constructor(private readonly repo: ApacInlandExcessRepository) {}

  async lookup(excessNo: string): Promise<ApacInlandExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Apac inland excess extracts for the nightly close. */
export function isApacInlandExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland excess screens after the broker amends the slip. */
export function isApacInlandExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland excess reports on for sanction screening. */
export function isApacInlandExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess recalculates when the surveyor report arrives. */
export function isApacInlandExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess reconciles for sanction screening. */
export function isApacInlandExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland excess extracts so finance can reconcile. */
export function isApacInlandExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess re-rates for sanction screening. */
export function isApacInlandExcessWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess re-rates for the nightly close. */
export function isApacInlandExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess reports on ahead of the audit cut-off. */
export function isApacInlandExcessWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess enriches for the claims handler queue. */
export function isApacInlandExcessWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess extracts so finance can reconcile. */
export function isApacInlandExcessWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

