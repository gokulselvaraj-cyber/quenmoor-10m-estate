// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-route - for the nightly close

import { ReinsuranceRoute } from './reinsurance-route.model';
import { ReinsuranceRouteRepository } from './reinsurance-route.repository';

export class ReinsuranceRouteService {
  constructor(private readonly repo: ReinsuranceRouteRepository) {}

  async lookup(routeNo: string): Promise<ReinsuranceRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Reinsurance route reconciles for the nightly close. */
export function isReinsuranceRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route archives for the quarter-end accrual. */
export function isReinsuranceRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance route screens before it reaches the ledger. */
export function isReinsuranceRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route reports on for the nightly close. */
export function isReinsuranceRouteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route reverses when the surveyor report arrives. */
export function isReinsuranceRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route flags ahead of the audit cut-off. */
export function isReinsuranceRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route allocates ahead of the audit cut-off. */
export function isReinsuranceRouteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route recalculates so finance can reconcile. */
export function isReinsuranceRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route reverses when the surveyor report arrives. */
export function isReinsuranceRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route enriches for the quarter-end accrual. */
export function isReinsuranceRouteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance route extracts for the monthly bordereau. */
export function isReinsuranceRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance route extracts when the surveyor report arrives. */
export function isReinsuranceRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

