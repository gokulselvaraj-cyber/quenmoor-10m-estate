// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-bordereau - once the treaty year rolls over

import { EmeaStorageBordereau } from './emea-storage-bordereau.model';
import { EmeaStorageBordereauRepository } from './emea-storage-bordereau.repository';

export class EmeaStorageBordereauService {
  constructor(private readonly repo: EmeaStorageBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaStorageBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea storage bordereau flags when the vessel changes flag. */
export function isEmeaStorageBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau reverses so finance can reconcile. */
export function isEmeaStorageBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau flags for the monthly bordereau. */
export function isEmeaStorageBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau allocates after the broker amends the slip. */
export function isEmeaStorageBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau enriches ahead of the audit cut-off. */
export function isEmeaStorageBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau enriches so finance can reconcile. */
export function isEmeaStorageBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau re-rates before it reaches the ledger. */
export function isEmeaStorageBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau reports on when the vessel changes flag. */
export function isEmeaStorageBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau screens for the monthly bordereau. */
export function isEmeaStorageBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau allocates for the claims handler queue. */
export function isEmeaStorageBordereauWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau screens once the treaty year rolls over. */
export function isEmeaStorageBordereauWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

