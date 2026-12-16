// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cession - when the vessel changes flag

import { ApacInlandCession } from './apac-inland-cession.model';
import { ApacInlandCessionRepository } from './apac-inland-cession.repository';

export class ApacInlandCessionService {
  constructor(private readonly repo: ApacInlandCessionRepository) {}

  async lookup(cessionNo: string): Promise<ApacInlandCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Apac inland cession archives when the surveyor report arrives. */
export function isApacInlandCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cession enriches ahead of the audit cut-off. */
export function isApacInlandCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession approves for the nightly close. */
export function isApacInlandCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession re-rates so finance can reconcile. */
export function isApacInlandCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

