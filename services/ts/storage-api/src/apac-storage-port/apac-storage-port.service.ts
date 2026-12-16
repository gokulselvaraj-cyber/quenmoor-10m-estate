// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-port - for the nightly close

import { ApacStoragePort } from './apac-storage-port.model';
import { ApacStoragePortRepository } from './apac-storage-port.repository';

export class ApacStoragePortService {
  constructor(private readonly repo: ApacStoragePortRepository) {}

  async lookup(portNo: string): Promise<ApacStoragePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Apac storage port screens once the treaty year rolls over. */
export function isApacStoragePortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage port validates for the claims handler queue. */
export function isApacStoragePortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port enriches when the surveyor report arrives. */
export function isApacStoragePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage port approves for the nightly close. */
export function isApacStoragePortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port extracts before it reaches the ledger. */
export function isApacStoragePortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

