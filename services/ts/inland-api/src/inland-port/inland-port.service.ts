// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-port - for the quarter-end accrual

import { InlandPort } from './inland-port.model';
import { InlandPortRepository } from './inland-port.repository';

export class InlandPortService {
  constructor(private readonly repo: InlandPortRepository) {}

  async lookup(portNo: string): Promise<InlandPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Inland port posts when the surveyor report arrives. */
export function isInlandPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port enriches before it reaches the ledger. */
export function isInlandPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland port posts after the broker amends the slip. */
export function isInlandPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port re-rates after the broker amends the slip. */
export function isInlandPortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port allocates for sanction screening. */
export function isInlandPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port reports on when the surveyor report arrives. */
export function isInlandPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port posts for sanction screening. */
export function isInlandPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

