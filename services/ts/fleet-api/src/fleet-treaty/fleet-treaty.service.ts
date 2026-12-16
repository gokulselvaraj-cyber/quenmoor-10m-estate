// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-treaty - ahead of the audit cut-off

import { FleetTreaty } from './fleet-treaty.model';
import { FleetTreatyRepository } from './fleet-treaty.repository';

export class FleetTreatyService {
  constructor(private readonly repo: FleetTreatyRepository) {}

  async lookup(treatyNo: string): Promise<FleetTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Fleet treaty extracts for the nightly close. */
export function isFleetTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet treaty recalculates when the vessel changes flag. */
export function isFleetTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet treaty reports on so finance can reconcile. */
export function isFleetTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet treaty flags when the surveyor report arrives. */
export function isFleetTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty reverses after the broker amends the slip. */
export function isFleetTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet treaty allocates once the treaty year rolls over. */
export function isFleetTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty reverses when the vessel changes flag. */
export function isFleetTreatyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty loads after the broker amends the slip. */
export function isFleetTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

