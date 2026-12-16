// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-peril - for the quarter-end accrual

import { OffshorePeril } from './offshore-peril.model';
import { OffshorePerilRepository } from './offshore-peril.repository';

export class OffshorePerilService {
  constructor(private readonly repo: OffshorePerilRepository) {}

  async lookup(perilNo: string): Promise<OffshorePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Offshore peril approves so finance can reconcile. */
export function isOffshorePerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore peril screens before it reaches the ledger. */
export function isOffshorePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril flags before it reaches the ledger. */
export function isOffshorePerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril validates so finance can reconcile. */
export function isOffshorePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril approves before it reaches the ledger. */
export function isOffshorePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore peril re-rates when the surveyor report arrives. */
export function isOffshorePerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril posts after the broker amends the slip. */
export function isOffshorePerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

