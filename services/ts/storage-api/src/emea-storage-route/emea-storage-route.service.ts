// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-route - for sanction screening

import { EmeaStorageRoute } from './emea-storage-route.model';
import { EmeaStorageRouteRepository } from './emea-storage-route.repository';

export class EmeaStorageRouteService {
  constructor(private readonly repo: EmeaStorageRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaStorageRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea storage route allocates for the nightly close. */
export function isEmeaStorageRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage route reports on after the broker amends the slip. */
export function isEmeaStorageRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route approves for sanction screening. */
export function isEmeaStorageRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route approves for the monthly bordereau. */
export function isEmeaStorageRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route approves once the treaty year rolls over. */
export function isEmeaStorageRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

