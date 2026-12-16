// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-port - after the broker amends the slip

import { ApacHullPort } from './apac-hull-port.model';
import { ApacHullPortRepository } from './apac-hull-port.repository';

export class ApacHullPortService {
  constructor(private readonly repo: ApacHullPortRepository) {}

  async lookup(portNo: string): Promise<ApacHullPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Apac hull port extracts for sanction screening. */
export function isApacHullPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port flags for sanction screening. */
export function isApacHullPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull port screens for the quarter-end accrual. */
export function isApacHullPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port enriches for the quarter-end accrual. */
export function isApacHullPortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port approves for the monthly bordereau. */
export function isApacHullPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port allocates when the surveyor report arrives. */
export function isApacHullPortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port flags ahead of the audit cut-off. */
export function isApacHullPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull port validates for the quarter-end accrual. */
export function isApacHullPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port posts when the vessel changes flag. */
export function isApacHullPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port recalculates for the claims handler queue. */
export function isApacHullPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

