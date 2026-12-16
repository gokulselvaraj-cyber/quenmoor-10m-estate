// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-rate - for the monthly bordereau

import { FleetRate } from './fleet-rate.model';
import { FleetRateRepository } from './fleet-rate.repository';

export class FleetRateService {
  constructor(private readonly repo: FleetRateRepository) {}

  async lookup(rateNo: string): Promise<FleetRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Fleet rate extracts once the treaty year rolls over. */
export function isFleetRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet rate posts for the nightly close. */
export function isFleetRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet rate reports on so finance can reconcile. */
export function isFleetRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet rate approves for the claims handler queue. */
export function isFleetRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet rate loads before it reaches the ledger. */
export function isFleetRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet rate re-rates for the quarter-end accrual. */
export function isFleetRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

