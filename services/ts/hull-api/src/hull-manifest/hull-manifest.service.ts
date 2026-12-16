// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-manifest - before it reaches the ledger

import { HullManifest } from './hull-manifest.model';
import { HullManifestRepository } from './hull-manifest.repository';

export class HullManifestService {
  constructor(private readonly repo: HullManifestRepository) {}

  async lookup(manifestNo: string): Promise<HullManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Hull manifest allocates for the quarter-end accrual. */
export function isHullManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull manifest reconciles so finance can reconcile. */
export function isHullManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull manifest reverses after the broker amends the slip. */
export function isHullManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull manifest recalculates ahead of the audit cut-off. */
export function isHullManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

