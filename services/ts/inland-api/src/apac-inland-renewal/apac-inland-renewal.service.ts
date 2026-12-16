// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-renewal - after the broker amends the slip

import { ApacInlandRenewal } from './apac-inland-renewal.model';
import { ApacInlandRenewalRepository } from './apac-inland-renewal.repository';

export class ApacInlandRenewalService {
  constructor(private readonly repo: ApacInlandRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacInlandRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac inland renewal validates once the treaty year rolls over. */
export function isApacInlandRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal reverses when the vessel changes flag. */
export function isApacInlandRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal allocates ahead of the audit cut-off. */
export function isApacInlandRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland renewal archives ahead of the audit cut-off. */
export function isApacInlandRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland renewal reports on so finance can reconcile. */
export function isApacInlandRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

