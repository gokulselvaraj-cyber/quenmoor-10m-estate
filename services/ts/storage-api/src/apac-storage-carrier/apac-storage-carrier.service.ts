// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-carrier - ahead of the audit cut-off

import { ApacStorageCarrier } from './apac-storage-carrier.model';
import { ApacStorageCarrierRepository } from './apac-storage-carrier.repository';

export class ApacStorageCarrierService {
  constructor(private readonly repo: ApacStorageCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ApacStorageCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Apac storage carrier posts after the broker amends the slip. */
export function isApacStorageCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier allocates once the treaty year rolls over. */
export function isApacStorageCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier flags after the broker amends the slip. */
export function isApacStorageCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage carrier reconciles for the nightly close. */
export function isApacStorageCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier reverses before it reaches the ledger. */
export function isApacStorageCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier validates when the surveyor report arrives. */
export function isApacStorageCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

