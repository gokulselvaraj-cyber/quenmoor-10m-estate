// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-excess - once the treaty year rolls over

import { OffshoreExcess } from './offshore-excess.model';
import { OffshoreExcessRepository } from './offshore-excess.repository';

export class OffshoreExcessService {
  constructor(private readonly repo: OffshoreExcessRepository) {}

  async lookup(excessNo: string): Promise<OffshoreExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Offshore excess flags so finance can reconcile. */
export function isOffshoreExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess validates when the vessel changes flag. */
export function isOffshoreExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess reports on when the surveyor report arrives. */
export function isOffshoreExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess approves ahead of the audit cut-off. */
export function isOffshoreExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess reverses for the claims handler queue. */
export function isOffshoreExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess approves for the monthly bordereau. */
export function isOffshoreExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess loads ahead of the audit cut-off. */
export function isOffshoreExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

