// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-port - ahead of the audit cut-off

import { LiabilityPort } from './liability-port.model';
import { LiabilityPortRepository } from './liability-port.repository';

export class LiabilityPortService {
  constructor(private readonly repo: LiabilityPortRepository) {}

  async lookup(portNo: string): Promise<LiabilityPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Liability port approves for the monthly bordereau. */
export function isLiabilityPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port reports on once the treaty year rolls over. */
export function isLiabilityPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port archives for the nightly close. */
export function isLiabilityPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability port allocates for the claims handler queue. */
export function isLiabilityPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port reverses before it reaches the ledger. */
export function isLiabilityPortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port reverses so finance can reconcile. */
export function isLiabilityPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port archives for the quarter-end accrual. */
export function isLiabilityPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port reverses for the quarter-end accrual. */
export function isLiabilityPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

