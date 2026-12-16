// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-manifest - for the monthly bordereau

import { ApacReinsuranceManifest } from './apac-reinsurance-manifest.model';
import { ApacReinsuranceManifestRepository } from './apac-reinsurance-manifest.repository';

export class ApacReinsuranceManifestService {
  constructor(private readonly repo: ApacReinsuranceManifestRepository) {}

  async lookup(manifestNo: string): Promise<ApacReinsuranceManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Apac reinsurance manifest reverses once the treaty year rolls over. */
export function isApacReinsuranceManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest posts for the nightly close. */
export function isApacReinsuranceManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest recalculates once the treaty year rolls over. */
export function isApacReinsuranceManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest screens for the monthly bordereau. */
export function isApacReinsuranceManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest archives ahead of the audit cut-off. */
export function isApacReinsuranceManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest loads when the vessel changes flag. */
export function isApacReinsuranceManifestWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest loads after the broker amends the slip. */
export function isApacReinsuranceManifestWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest reports on once the treaty year rolls over. */
export function isApacReinsuranceManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest recalculates for sanction screening. */
export function isApacReinsuranceManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest enriches ahead of the audit cut-off. */
export function isApacReinsuranceManifestWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

