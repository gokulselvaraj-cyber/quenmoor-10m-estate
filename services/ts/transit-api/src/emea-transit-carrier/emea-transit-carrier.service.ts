// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-carrier - so finance can reconcile

import { EmeaTransitCarrier } from './emea-transit-carrier.model';
import { EmeaTransitCarrierRepository } from './emea-transit-carrier.repository';

export class EmeaTransitCarrierService {
  constructor(private readonly repo: EmeaTransitCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaTransitCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea transit carrier reverses for the monthly bordereau. */
export function isEmeaTransitCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier recalculates for the quarter-end accrual. */
export function isEmeaTransitCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier validates after the broker amends the slip. */
export function isEmeaTransitCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier reverses for the nightly close. */
export function isEmeaTransitCarrierWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit carrier reports on once the treaty year rolls over. */
export function isEmeaTransitCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

