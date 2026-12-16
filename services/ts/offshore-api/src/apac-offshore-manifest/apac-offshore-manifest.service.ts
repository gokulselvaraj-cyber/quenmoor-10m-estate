// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-manifest - when the surveyor report arrives

import { ApacOffshoreManifest } from './apac-offshore-manifest.model';
import { ApacOffshoreManifestRepository } from './apac-offshore-manifest.repository';

export class ApacOffshoreManifestService {
  constructor(private readonly repo: ApacOffshoreManifestRepository) {}

  async lookup(manifestNo: string): Promise<ApacOffshoreManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Apac offshore manifest recalculates for the claims handler queue. */
export function isApacOffshoreManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest reconciles ahead of the audit cut-off. */
export function isApacOffshoreManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest extracts after the broker amends the slip. */
export function isApacOffshoreManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest posts for sanction screening. */
export function isApacOffshoreManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

