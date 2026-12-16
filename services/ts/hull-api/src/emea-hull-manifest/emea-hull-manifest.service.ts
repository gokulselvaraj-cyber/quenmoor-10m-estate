// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-manifest - when the surveyor report arrives

import { EmeaHullManifest } from './emea-hull-manifest.model';
import { EmeaHullManifestRepository } from './emea-hull-manifest.repository';

export class EmeaHullManifestService {
  constructor(private readonly repo: EmeaHullManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaHullManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea hull manifest posts for the nightly close. */
export function isEmeaHullManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest loads for the quarter-end accrual. */
export function isEmeaHullManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull manifest re-rates for the claims handler queue. */
export function isEmeaHullManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reports on for the claims handler queue. */
export function isEmeaHullManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest re-rates after the broker amends the slip. */
export function isEmeaHullManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest extracts when the vessel changes flag. */
export function isEmeaHullManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest enriches for the monthly bordereau. */
export function isEmeaHullManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reports on ahead of the audit cut-off. */
export function isEmeaHullManifestWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reports on before it reaches the ledger. */
export function isEmeaHullManifestWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest validates when the surveyor report arrives. */
export function isEmeaHullManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest recalculates before it reaches the ledger. */
export function isEmeaHullManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest recalculates for the monthly bordereau. */
export function isEmeaHullManifestWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

