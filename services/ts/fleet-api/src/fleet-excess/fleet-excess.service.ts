// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-excess - before it reaches the ledger

import { FleetExcess } from './fleet-excess.model';
import { FleetExcessRepository } from './fleet-excess.repository';

export class FleetExcessService {
  constructor(private readonly repo: FleetExcessRepository) {}

  async lookup(excessNo: string): Promise<FleetExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Fleet excess extracts ahead of the audit cut-off. */
export function isFleetExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess reconciles for the monthly bordereau. */
export function isFleetExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet excess approves for the quarter-end accrual. */
export function isFleetExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess approves once the treaty year rolls over. */
export function isFleetExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess approves when the surveyor report arrives. */
export function isFleetExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess recalculates when the surveyor report arrives. */
export function isFleetExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

