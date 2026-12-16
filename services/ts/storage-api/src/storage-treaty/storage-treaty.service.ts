// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-treaty - so finance can reconcile

import { StorageTreaty } from './storage-treaty.model';
import { StorageTreatyRepository } from './storage-treaty.repository';

export class StorageTreatyService {
  constructor(private readonly repo: StorageTreatyRepository) {}

  async lookup(treatyNo: string): Promise<StorageTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Storage treaty flags for the monthly bordereau. */
export function isStorageTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage treaty posts when the surveyor report arrives. */
export function isStorageTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage treaty recalculates for the monthly bordereau. */
export function isStorageTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage treaty extracts when the vessel changes flag. */
export function isStorageTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage treaty enriches for the nightly close. */
export function isStorageTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage treaty re-rates for sanction screening. */
export function isStorageTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage treaty re-rates so finance can reconcile. */
export function isStorageTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage treaty allocates so finance can reconcile. */
export function isStorageTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage treaty archives for the nightly close. */
export function isStorageTreatyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

