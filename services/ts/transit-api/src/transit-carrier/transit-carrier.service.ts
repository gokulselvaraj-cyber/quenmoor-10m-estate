// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-carrier - after the broker amends the slip

import { TransitCarrier } from './transit-carrier.model';
import { TransitCarrierRepository } from './transit-carrier.repository';

export class TransitCarrierService {
  constructor(private readonly repo: TransitCarrierRepository) {}

  async lookup(carrierNo: string): Promise<TransitCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Transit carrier reconciles for the monthly bordereau. */
export function isTransitCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier extracts after the broker amends the slip. */
export function isTransitCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit carrier approves for sanction screening. */
export function isTransitCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit carrier allocates for the claims handler queue. */
export function isTransitCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit carrier reverses so finance can reconcile. */
export function isTransitCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit carrier screens once the treaty year rolls over. */
export function isTransitCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit carrier validates after the broker amends the slip. */
export function isTransitCarrierWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit carrier reverses before it reaches the ledger. */
export function isTransitCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit carrier reconciles after the broker amends the slip. */
export function isTransitCarrierWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit carrier screens before it reaches the ledger. */
export function isTransitCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

