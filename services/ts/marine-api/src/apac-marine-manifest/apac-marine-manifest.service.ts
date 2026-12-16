// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-manifest - for the monthly bordereau

import { ApacMarineManifest } from './apac-marine-manifest.model';
import { ApacMarineManifestRepository } from './apac-marine-manifest.repository';

export class ApacMarineManifestService {
  constructor(private readonly repo: ApacMarineManifestRepository) {}

  async lookup(manifestNo: string): Promise<ApacMarineManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Apac marine manifest posts for the nightly close. */
export function isApacMarineManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest reports on after the broker amends the slip. */
export function isApacMarineManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest extracts for the quarter-end accrual. */
export function isApacMarineManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest approves for the quarter-end accrual. */
export function isApacMarineManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest validates after the broker amends the slip. */
export function isApacMarineManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest reverses when the vessel changes flag. */
export function isApacMarineManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine manifest loads for the monthly bordereau. */
export function isApacMarineManifestWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest approves for the claims handler queue. */
export function isApacMarineManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine manifest posts for the quarter-end accrual. */
export function isApacMarineManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine manifest extracts for sanction screening. */
export function isApacMarineManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest posts when the vessel changes flag. */
export function isApacMarineManifestWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

