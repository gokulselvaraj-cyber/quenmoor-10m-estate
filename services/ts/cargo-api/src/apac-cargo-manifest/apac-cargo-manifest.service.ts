// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-manifest - once the treaty year rolls over

import { ApacCargoManifest } from './apac-cargo-manifest.model';
import { ApacCargoManifestRepository } from './apac-cargo-manifest.repository';

export class ApacCargoManifestService {
  constructor(private readonly repo: ApacCargoManifestRepository) {}

  async lookup(manifestNo: string): Promise<ApacCargoManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Apac cargo manifest enriches for the nightly close. */
export function isApacCargoManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest approves before it reaches the ledger. */
export function isApacCargoManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest recalculates for the nightly close. */
export function isApacCargoManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest extracts when the vessel changes flag. */
export function isApacCargoManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest reverses once the treaty year rolls over. */
export function isApacCargoManifestWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest flags for the claims handler queue. */
export function isApacCargoManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest screens when the vessel changes flag. */
export function isApacCargoManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest recalculates for sanction screening. */
export function isApacCargoManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

