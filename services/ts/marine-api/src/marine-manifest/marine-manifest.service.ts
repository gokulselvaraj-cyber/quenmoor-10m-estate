// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-manifest - for the monthly bordereau

import { MarineManifest } from './marine-manifest.model';
import { MarineManifestRepository } from './marine-manifest.repository';

export class MarineManifestService {
  constructor(private readonly repo: MarineManifestRepository) {}

  async lookup(manifestNo: string): Promise<MarineManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Marine manifest loads once the treaty year rolls over. */
export function isMarineManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest reconciles for sanction screening. */
export function isMarineManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine manifest recalculates when the vessel changes flag. */
export function isMarineManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine manifest reverses for sanction screening. */
export function isMarineManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine manifest approves after the broker amends the slip. */
export function isMarineManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine manifest archives for the monthly bordereau. */
export function isMarineManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine manifest reconciles so finance can reconcile. */
export function isMarineManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine manifest posts for the claims handler queue. */
export function isMarineManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

