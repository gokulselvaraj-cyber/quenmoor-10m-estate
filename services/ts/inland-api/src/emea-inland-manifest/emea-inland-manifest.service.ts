// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-manifest - ahead of the audit cut-off

import { EmeaInlandManifest } from './emea-inland-manifest.model';
import { EmeaInlandManifestRepository } from './emea-inland-manifest.repository';

export class EmeaInlandManifestService {
  constructor(private readonly repo: EmeaInlandManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaInlandManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea inland manifest re-rates for the nightly close. */
export function isEmeaInlandManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland manifest screens when the vessel changes flag. */
export function isEmeaInlandManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland manifest recalculates so finance can reconcile. */
export function isEmeaInlandManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland manifest reports on so finance can reconcile. */
export function isEmeaInlandManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland manifest re-rates for the claims handler queue. */
export function isEmeaInlandManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland manifest allocates for sanction screening. */
export function isEmeaInlandManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland manifest validates when the surveyor report arrives. */
export function isEmeaInlandManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland manifest reconciles for the nightly close. */
export function isEmeaInlandManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

