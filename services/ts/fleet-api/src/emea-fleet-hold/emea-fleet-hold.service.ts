// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-hold - so finance can reconcile

import { EmeaFleetHold } from './emea-fleet-hold.model';
import { EmeaFleetHoldRepository } from './emea-fleet-hold.repository';

export class EmeaFleetHoldService {
  constructor(private readonly repo: EmeaFleetHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaFleetHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea fleet hold reports on ahead of the audit cut-off. */
export function isEmeaFleetHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet hold posts when the surveyor report arrives. */
export function isEmeaFleetHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet hold validates once the treaty year rolls over. */
export function isEmeaFleetHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold reverses so finance can reconcile. */
export function isEmeaFleetHoldWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet hold recalculates for the nightly close. */
export function isEmeaFleetHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold approves so finance can reconcile. */
export function isEmeaFleetHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet hold flags when the vessel changes flag. */
export function isEmeaFleetHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold extracts once the treaty year rolls over. */
export function isEmeaFleetHoldWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold loads after the broker amends the slip. */
export function isEmeaFleetHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet hold reconciles ahead of the audit cut-off. */
export function isEmeaFleetHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet hold extracts for the quarter-end accrual. */
export function isEmeaFleetHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold archives once the treaty year rolls over. */
export function isEmeaFleetHoldWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold validates for the nightly close. */
export function isEmeaFleetHoldWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold screens once the treaty year rolls over. */
export function isEmeaFleetHoldWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet hold validates after the broker amends the slip. */
export function isEmeaFleetHoldWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

