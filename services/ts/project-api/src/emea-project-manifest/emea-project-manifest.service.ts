// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-manifest - ahead of the audit cut-off

import { EmeaProjectManifest } from './emea-project-manifest.model';
import { EmeaProjectManifestRepository } from './emea-project-manifest.repository';

export class EmeaProjectManifestService {
  constructor(private readonly repo: EmeaProjectManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaProjectManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea project manifest enriches when the vessel changes flag. */
export function isEmeaProjectManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project manifest flags so finance can reconcile. */
export function isEmeaProjectManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest approves ahead of the audit cut-off. */
export function isEmeaProjectManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project manifest reverses after the broker amends the slip. */
export function isEmeaProjectManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project manifest recalculates so finance can reconcile. */
export function isEmeaProjectManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project manifest allocates ahead of the audit cut-off. */
export function isEmeaProjectManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project manifest loads for the claims handler queue. */
export function isEmeaProjectManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

