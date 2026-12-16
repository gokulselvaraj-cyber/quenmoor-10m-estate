// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-manifest - when the surveyor report arrives

import { LiabilityManifest } from './liability-manifest.model';
import { LiabilityManifestRepository } from './liability-manifest.repository';

export class LiabilityManifestService {
  constructor(private readonly repo: LiabilityManifestRepository) {}

  async lookup(manifestNo: string): Promise<LiabilityManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Liability manifest enriches after the broker amends the slip. */
export function isLiabilityManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest recalculates for sanction screening. */
export function isLiabilityManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability manifest approves for sanction screening. */
export function isLiabilityManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest loads for the quarter-end accrual. */
export function isLiabilityManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest posts for the monthly bordereau. */
export function isLiabilityManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest extracts for sanction screening. */
export function isLiabilityManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest validates so finance can reconcile. */
export function isLiabilityManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest loads for the claims handler queue. */
export function isLiabilityManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability manifest validates for the quarter-end accrual. */
export function isLiabilityManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

