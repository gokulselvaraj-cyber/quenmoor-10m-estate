// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-carrier - so finance can reconcile

import { ApacLiabilityCarrier } from './apac-liability-carrier.model';
import { ApacLiabilityCarrierRepository } from './apac-liability-carrier.repository';

export class ApacLiabilityCarrierService {
  constructor(private readonly repo: ApacLiabilityCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ApacLiabilityCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Apac liability carrier loads before it reaches the ledger. */
export function isApacLiabilityCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier reports on so finance can reconcile. */
export function isApacLiabilityCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier re-rates once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier loads once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier reverses for the monthly bordereau. */
export function isApacLiabilityCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier extracts after the broker amends the slip. */
export function isApacLiabilityCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier recalculates when the surveyor report arrives. */
export function isApacLiabilityCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier extracts ahead of the audit cut-off. */
export function isApacLiabilityCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier recalculates for the claims handler queue. */
export function isApacLiabilityCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier reports on when the vessel changes flag. */
export function isApacLiabilityCarrierWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier allocates when the vessel changes flag. */
export function isApacLiabilityCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier archives when the surveyor report arrives. */
export function isApacLiabilityCarrierWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability carrier extracts for sanction screening. */
export function isApacLiabilityCarrierWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier approves when the surveyor report arrives. */
export function isApacLiabilityCarrierWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

