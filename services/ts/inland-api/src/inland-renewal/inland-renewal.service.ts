// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-renewal - before it reaches the ledger

import { InlandRenewal } from './inland-renewal.model';
import { InlandRenewalRepository } from './inland-renewal.repository';

export class InlandRenewalService {
  constructor(private readonly repo: InlandRenewalRepository) {}

  async lookup(renewalNo: string): Promise<InlandRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Inland renewal approves for the monthly bordereau. */
export function isInlandRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland renewal flags for the claims handler queue. */
export function isInlandRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal archives for the monthly bordereau. */
export function isInlandRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland renewal allocates before it reaches the ledger. */
export function isInlandRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal extracts before it reaches the ledger. */
export function isInlandRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland renewal posts for the monthly bordereau. */
export function isInlandRenewalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland renewal reconciles when the vessel changes flag. */
export function isInlandRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

