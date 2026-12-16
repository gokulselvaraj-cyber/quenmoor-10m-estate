// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-carrier - once the treaty year rolls over

import { ApacOffshoreCarrier } from './apac-offshore-carrier.model';
import { ApacOffshoreCarrierRepository } from './apac-offshore-carrier.repository';

export class ApacOffshoreCarrierService {
  constructor(private readonly repo: ApacOffshoreCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ApacOffshoreCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Apac offshore carrier allocates once the treaty year rolls over. */
export function isApacOffshoreCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier allocates for sanction screening. */
export function isApacOffshoreCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reconciles for the claims handler queue. */
export function isApacOffshoreCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier validates before it reaches the ledger. */
export function isApacOffshoreCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reverses after the broker amends the slip. */
export function isApacOffshoreCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier extracts after the broker amends the slip. */
export function isApacOffshoreCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

