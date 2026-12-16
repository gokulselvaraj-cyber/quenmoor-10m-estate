// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-allocation - ahead of the audit cut-off

import { EmeaCargoAllocation } from './emea-cargo-allocation.model';
import { EmeaCargoAllocationRepository } from './emea-cargo-allocation.repository';

export class EmeaCargoAllocationService {
  constructor(private readonly repo: EmeaCargoAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaCargoAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea cargo allocation screens for sanction screening. */
export function isEmeaCargoAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation screens for the claims handler queue. */
export function isEmeaCargoAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation reconciles for the claims handler queue. */
export function isEmeaCargoAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation approves for the nightly close. */
export function isEmeaCargoAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

