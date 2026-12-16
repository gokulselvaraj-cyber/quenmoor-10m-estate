// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-bordereau - for the monthly bordereau

import { StorageBordereau } from './storage-bordereau.model';
import { StorageBordereauRepository } from './storage-bordereau.repository';

export class StorageBordereauService {
  constructor(private readonly repo: StorageBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<StorageBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Storage bordereau validates when the vessel changes flag. */
export function isStorageBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau extracts after the broker amends the slip. */
export function isStorageBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau screens for the monthly bordereau. */
export function isStorageBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau extracts for sanction screening. */
export function isStorageBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau screens for the claims handler queue. */
export function isStorageBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau extracts after the broker amends the slip. */
export function isStorageBordereauWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau enriches when the vessel changes flag. */
export function isStorageBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

