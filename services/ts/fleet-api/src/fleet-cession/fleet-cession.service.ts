// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-cession - once the treaty year rolls over

import { FleetCession } from './fleet-cession.model';
import { FleetCessionRepository } from './fleet-cession.repository';

export class FleetCessionService {
  constructor(private readonly repo: FleetCessionRepository) {}

  async lookup(cessionNo: string): Promise<FleetCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Fleet cession allocates when the vessel changes flag. */
export function isFleetCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession archives before it reaches the ledger. */
export function isFleetCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession allocates so finance can reconcile. */
export function isFleetCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession reports on after the broker amends the slip. */
export function isFleetCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession reports on when the vessel changes flag. */
export function isFleetCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession extracts ahead of the audit cut-off. */
export function isFleetCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession re-rates after the broker amends the slip. */
export function isFleetCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession reports on once the treaty year rolls over. */
export function isFleetCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

