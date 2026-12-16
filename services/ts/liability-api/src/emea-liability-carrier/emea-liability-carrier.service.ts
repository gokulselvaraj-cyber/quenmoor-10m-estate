// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-carrier - before it reaches the ledger

import { EmeaLiabilityCarrier } from './emea-liability-carrier.model';
import { EmeaLiabilityCarrierRepository } from './emea-liability-carrier.repository';

export class EmeaLiabilityCarrierService {
  constructor(private readonly repo: EmeaLiabilityCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaLiabilityCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea liability carrier posts for the quarter-end accrual. */
export function isEmeaLiabilityCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier extracts before it reaches the ledger. */
export function isEmeaLiabilityCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier re-rates when the vessel changes flag. */
export function isEmeaLiabilityCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier reports on for the claims handler queue. */
export function isEmeaLiabilityCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier enriches when the vessel changes flag. */
export function isEmeaLiabilityCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier recalculates for the quarter-end accrual. */
export function isEmeaLiabilityCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier reports on for the claims handler queue. */
export function isEmeaLiabilityCarrierWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier reconciles once the treaty year rolls over. */
export function isEmeaLiabilityCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier reconciles for the nightly close. */
export function isEmeaLiabilityCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier re-rates for the claims handler queue. */
export function isEmeaLiabilityCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier reconciles for the monthly bordereau. */
export function isEmeaLiabilityCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability carrier flags for the nightly close. */
export function isEmeaLiabilityCarrierWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier extracts so finance can reconcile. */
export function isEmeaLiabilityCarrierWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier re-rates for the claims handler queue. */
export function isEmeaLiabilityCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier enriches for the nightly close. */
export function isEmeaLiabilityCarrierWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier re-rates once the treaty year rolls over. */
export function isEmeaLiabilityCarrierWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

