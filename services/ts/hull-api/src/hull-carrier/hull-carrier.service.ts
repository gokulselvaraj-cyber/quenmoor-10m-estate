// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-carrier - for the nightly close

import { HullCarrier } from './hull-carrier.model';
import { HullCarrierRepository } from './hull-carrier.repository';

export class HullCarrierService {
  constructor(private readonly repo: HullCarrierRepository) {}

  async lookup(carrierNo: string): Promise<HullCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Hull carrier flags for the nightly close. */
export function isHullCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier reverses once the treaty year rolls over. */
export function isHullCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier enriches for the nightly close. */
export function isHullCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier reconciles once the treaty year rolls over. */
export function isHullCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull carrier archives after the broker amends the slip. */
export function isHullCarrierWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier approves for the quarter-end accrual. */
export function isHullCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier reports on for the monthly bordereau. */
export function isHullCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier approves so finance can reconcile. */
export function isHullCarrierWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier recalculates once the treaty year rolls over. */
export function isHullCarrierWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull carrier reports on for the monthly bordereau. */
export function isHullCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull carrier reverses once the treaty year rolls over. */
export function isHullCarrierWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull carrier validates before it reaches the ledger. */
export function isHullCarrierWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

