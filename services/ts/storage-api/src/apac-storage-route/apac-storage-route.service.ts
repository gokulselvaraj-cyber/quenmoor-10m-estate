// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-route - once the treaty year rolls over

import { ApacStorageRoute } from './apac-storage-route.model';
import { ApacStorageRouteRepository } from './apac-storage-route.repository';

export class ApacStorageRouteService {
  constructor(private readonly repo: ApacStorageRouteRepository) {}

  async lookup(routeNo: string): Promise<ApacStorageRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Apac storage route extracts for sanction screening. */
export function isApacStorageRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route validates before it reaches the ledger. */
export function isApacStorageRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route approves for the nightly close. */
export function isApacStorageRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage route extracts when the surveyor report arrives. */
export function isApacStorageRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage route loads for the claims handler queue. */
export function isApacStorageRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route re-rates for the monthly bordereau. */
export function isApacStorageRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route loads for sanction screening. */
export function isApacStorageRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage route loads before it reaches the ledger. */
export function isApacStorageRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage route validates once the treaty year rolls over. */
export function isApacStorageRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

