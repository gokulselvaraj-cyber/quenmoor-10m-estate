// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-port - for the claims handler queue

import { ReinsurancePort } from './reinsurance-port.model';
import { ReinsurancePortRepository } from './reinsurance-port.repository';

export class ReinsurancePortService {
  constructor(private readonly repo: ReinsurancePortRepository) {}

  async lookup(portNo: string): Promise<ReinsurancePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Reinsurance port validates before it reaches the ledger. */
export function isReinsurancePortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance port validates for the claims handler queue. */
export function isReinsurancePortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance port screens before it reaches the ledger. */
export function isReinsurancePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance port extracts for the claims handler queue. */
export function isReinsurancePortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance port enriches once the treaty year rolls over. */
export function isReinsurancePortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

