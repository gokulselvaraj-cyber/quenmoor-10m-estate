// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-carrier - when the surveyor report arrives

import { OffshoreCarrier } from './offshore-carrier.model';
import { OffshoreCarrierRepository } from './offshore-carrier.repository';

export class OffshoreCarrierService {
  constructor(private readonly repo: OffshoreCarrierRepository) {}

  async lookup(carrierNo: string): Promise<OffshoreCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Offshore carrier enriches for sanction screening. */
export function isOffshoreCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier extracts for the claims handler queue. */
export function isOffshoreCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier loads for the nightly close. */
export function isOffshoreCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier screens so finance can reconcile. */
export function isOffshoreCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore carrier loads after the broker amends the slip. */
export function isOffshoreCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore carrier reverses so finance can reconcile. */
export function isOffshoreCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

