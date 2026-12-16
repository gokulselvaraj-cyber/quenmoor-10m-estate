// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-manifest - ahead of the audit cut-off

import { ApacLiabilityManifest } from './apac-liability-manifest.model';
import { ApacLiabilityManifestRepository } from './apac-liability-manifest.repository';

export class ApacLiabilityManifestService {
  constructor(private readonly repo: ApacLiabilityManifestRepository) {}

  async lookup(manifestNo: string): Promise<ApacLiabilityManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Apac liability manifest allocates so finance can reconcile. */
export function isApacLiabilityManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest flags so finance can reconcile. */
export function isApacLiabilityManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest allocates for the claims handler queue. */
export function isApacLiabilityManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest screens for the claims handler queue. */
export function isApacLiabilityManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest extracts for the nightly close. */
export function isApacLiabilityManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest allocates for the claims handler queue. */
export function isApacLiabilityManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability manifest enriches for sanction screening. */
export function isApacLiabilityManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest approves so finance can reconcile. */
export function isApacLiabilityManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest recalculates after the broker amends the slip. */
export function isApacLiabilityManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest allocates for the nightly close. */
export function isApacLiabilityManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest recalculates for the claims handler queue. */
export function isApacLiabilityManifestWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest extracts for sanction screening. */
export function isApacLiabilityManifestWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest approves when the surveyor report arrives. */
export function isApacLiabilityManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest reconciles for sanction screening. */
export function isApacLiabilityManifestWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest posts ahead of the audit cut-off. */
export function isApacLiabilityManifestWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability manifest archives when the surveyor report arrives. */
export function isApacLiabilityManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

