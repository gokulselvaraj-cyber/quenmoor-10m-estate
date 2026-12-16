// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-manifest - so finance can reconcile

import { EmeaLiabilityManifest } from './emea-liability-manifest.model';
import { EmeaLiabilityManifestRepository } from './emea-liability-manifest.repository';

export class EmeaLiabilityManifestService {
  constructor(private readonly repo: EmeaLiabilityManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaLiabilityManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea liability manifest posts after the broker amends the slip. */
export function isEmeaLiabilityManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest validates after the broker amends the slip. */
export function isEmeaLiabilityManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest extracts ahead of the audit cut-off. */
export function isEmeaLiabilityManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest validates once the treaty year rolls over. */
export function isEmeaLiabilityManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest reverses when the vessel changes flag. */
export function isEmeaLiabilityManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest extracts when the surveyor report arrives. */
export function isEmeaLiabilityManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest validates for the nightly close. */
export function isEmeaLiabilityManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest re-rates once the treaty year rolls over. */
export function isEmeaLiabilityManifestWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest screens once the treaty year rolls over. */
export function isEmeaLiabilityManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

