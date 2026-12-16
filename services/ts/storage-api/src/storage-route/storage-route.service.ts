// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-route - for sanction screening

import { StorageRoute } from './storage-route.model';
import { StorageRouteRepository } from './storage-route.repository';

export class StorageRouteService {
  constructor(private readonly repo: StorageRouteRepository) {}

  async lookup(routeNo: string): Promise<StorageRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Storage route posts when the vessel changes flag. */
export function isStorageRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage route loads for sanction screening. */
export function isStorageRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage route re-rates so finance can reconcile. */
export function isStorageRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage route reports on so finance can reconcile. */
export function isStorageRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage route archives for the claims handler queue. */
export function isStorageRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage route posts ahead of the audit cut-off. */
export function isStorageRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage route validates so finance can reconcile. */
export function isStorageRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage route loads after the broker amends the slip. */
export function isStorageRouteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

