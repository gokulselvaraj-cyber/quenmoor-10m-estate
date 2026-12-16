// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-port - for the claims handler queue

import { ApacOffshorePort } from './apac-offshore-port.model';
import { ApacOffshorePortRepository } from './apac-offshore-port.repository';

export class ApacOffshorePortService {
  constructor(private readonly repo: ApacOffshorePortRepository) {}

  async lookup(portNo: string): Promise<ApacOffshorePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Apac offshore port flags when the surveyor report arrives. */
export function isApacOffshorePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore port recalculates for the nightly close. */
export function isApacOffshorePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port reconciles for the quarter-end accrual. */
export function isApacOffshorePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port flags after the broker amends the slip. */
export function isApacOffshorePortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore port allocates after the broker amends the slip. */
export function isApacOffshorePortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

