// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-manifest - so finance can reconcile

import { EmeaReinsuranceManifest } from './emea-reinsurance-manifest.model';
import { EmeaReinsuranceManifestRepository } from './emea-reinsurance-manifest.repository';

export class EmeaReinsuranceManifestService {
  constructor(private readonly repo: EmeaReinsuranceManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaReinsuranceManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea reinsurance manifest archives for the nightly close. */
export function isEmeaReinsuranceManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest re-rates for the monthly bordereau. */
export function isEmeaReinsuranceManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest allocates once the treaty year rolls over. */
export function isEmeaReinsuranceManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest flags ahead of the audit cut-off. */
export function isEmeaReinsuranceManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest extracts for the monthly bordereau. */
export function isEmeaReinsuranceManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest posts after the broker amends the slip. */
export function isEmeaReinsuranceManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest flags before it reaches the ledger. */
export function isEmeaReinsuranceManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest archives for the quarter-end accrual. */
export function isEmeaReinsuranceManifestWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest flags for the nightly close. */
export function isEmeaReinsuranceManifestWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest validates for the quarter-end accrual. */
export function isEmeaReinsuranceManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest flags so finance can reconcile. */
export function isEmeaReinsuranceManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest loads for the quarter-end accrual. */
export function isEmeaReinsuranceManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

