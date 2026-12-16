// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-manifest - ahead of the audit cut-off

import { EmeaTransitManifest } from './emea-transit-manifest.model';
import { EmeaTransitManifestRepository } from './emea-transit-manifest.repository';

export class EmeaTransitManifestService {
  constructor(private readonly repo: EmeaTransitManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaTransitManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea transit manifest reverses once the treaty year rolls over. */
export function isEmeaTransitManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit manifest extracts for the claims handler queue. */
export function isEmeaTransitManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit manifest allocates for the monthly bordereau. */
export function isEmeaTransitManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit manifest archives when the surveyor report arrives. */
export function isEmeaTransitManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest reverses ahead of the audit cut-off. */
export function isEmeaTransitManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

