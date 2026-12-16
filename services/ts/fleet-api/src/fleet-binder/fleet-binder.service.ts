// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-binder - for the claims handler queue

import { FleetBinder } from './fleet-binder.model';
import { FleetBinderRepository } from './fleet-binder.repository';

export class FleetBinderService {
  constructor(private readonly repo: FleetBinderRepository) {}

  async lookup(binderNo: string): Promise<FleetBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Fleet binder recalculates when the vessel changes flag. */
export function isFleetBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet binder recalculates before it reaches the ledger. */
export function isFleetBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet binder flags when the vessel changes flag. */
export function isFleetBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet binder recalculates for the quarter-end accrual. */
export function isFleetBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet binder reconciles after the broker amends the slip. */
export function isFleetBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder extracts for the nightly close. */
export function isFleetBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder reconciles before it reaches the ledger. */
export function isFleetBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

