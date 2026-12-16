// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-carrier - once the treaty year rolls over

import { EmeaFleetCarrier } from './emea-fleet-carrier.model';
import { EmeaFleetCarrierRepository } from './emea-fleet-carrier.repository';

export class EmeaFleetCarrierService {
  constructor(private readonly repo: EmeaFleetCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaFleetCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea fleet carrier archives after the broker amends the slip. */
export function isEmeaFleetCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier allocates for sanction screening. */
export function isEmeaFleetCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier approves for the nightly close. */
export function isEmeaFleetCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier approves for the claims handler queue. */
export function isEmeaFleetCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier loads when the surveyor report arrives. */
export function isEmeaFleetCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier loads after the broker amends the slip. */
export function isEmeaFleetCarrierWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier approves for sanction screening. */
export function isEmeaFleetCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier reconciles for the quarter-end accrual. */
export function isEmeaFleetCarrierWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier enriches for the monthly bordereau. */
export function isEmeaFleetCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier enriches so finance can reconcile. */
export function isEmeaFleetCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier reports on after the broker amends the slip. */
export function isEmeaFleetCarrierWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

