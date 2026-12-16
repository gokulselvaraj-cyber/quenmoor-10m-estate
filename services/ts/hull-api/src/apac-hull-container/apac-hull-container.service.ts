// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-container - after the broker amends the slip

import { ApacHullContainer } from './apac-hull-container.model';
import { ApacHullContainerRepository } from './apac-hull-container.repository';

export class ApacHullContainerService {
  constructor(private readonly repo: ApacHullContainerRepository) {}

  async lookup(containerNo: string): Promise<ApacHullContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Apac hull container flags before it reaches the ledger. */
export function isApacHullContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull container flags ahead of the audit cut-off. */
export function isApacHullContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull container extracts so finance can reconcile. */
export function isApacHullContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull container reports on after the broker amends the slip. */
export function isApacHullContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container approves for the monthly bordereau. */
export function isApacHullContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container approves for the quarter-end accrual. */
export function isApacHullContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container loads when the surveyor report arrives. */
export function isApacHullContainerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container screens so finance can reconcile. */
export function isApacHullContainerWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

