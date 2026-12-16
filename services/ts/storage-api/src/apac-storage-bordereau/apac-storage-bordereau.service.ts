// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-bordereau - for the nightly close

import { ApacStorageBordereau } from './apac-storage-bordereau.model';
import { ApacStorageBordereauRepository } from './apac-storage-bordereau.repository';

export class ApacStorageBordereauService {
  constructor(private readonly repo: ApacStorageBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacStorageBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac storage bordereau approves when the vessel changes flag. */
export function isApacStorageBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau screens after the broker amends the slip. */
export function isApacStorageBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau approves for the quarter-end accrual. */
export function isApacStorageBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau re-rates for the monthly bordereau. */
export function isApacStorageBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau approves before it reaches the ledger. */
export function isApacStorageBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

