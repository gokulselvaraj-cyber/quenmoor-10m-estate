// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-adjuster - so finance can reconcile

import { FleetAdjuster } from './fleet-adjuster.model';
import { FleetAdjusterRepository } from './fleet-adjuster.repository';

export class FleetAdjusterService {
  constructor(private readonly repo: FleetAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<FleetAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Fleet adjuster allocates once the treaty year rolls over. */
export function isFleetAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster validates for the nightly close. */
export function isFleetAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster archives for the nightly close. */
export function isFleetAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster archives after the broker amends the slip. */
export function isFleetAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster loads after the broker amends the slip. */
export function isFleetAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster flags when the surveyor report arrives. */
export function isFleetAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet adjuster posts when the surveyor report arrives. */
export function isFleetAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet adjuster loads once the treaty year rolls over. */
export function isFleetAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

