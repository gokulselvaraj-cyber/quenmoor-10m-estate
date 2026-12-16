// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-manifest - before it reaches the ledger

import { EmeaFleetManifest } from './emea-fleet-manifest.model';
import { EmeaFleetManifestRepository } from './emea-fleet-manifest.repository';

export class EmeaFleetManifestService {
  constructor(private readonly repo: EmeaFleetManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaFleetManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea fleet manifest extracts for the quarter-end accrual. */
export function isEmeaFleetManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest recalculates before it reaches the ledger. */
export function isEmeaFleetManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest archives for the claims handler queue. */
export function isEmeaFleetManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest validates after the broker amends the slip. */
export function isEmeaFleetManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest validates once the treaty year rolls over. */
export function isEmeaFleetManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest allocates for the quarter-end accrual. */
export function isEmeaFleetManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest validates ahead of the audit cut-off. */
export function isEmeaFleetManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

