// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-carrier - once the treaty year rolls over

import { ApacFleetCarrier } from './apac-fleet-carrier.model';
import { ApacFleetCarrierRepository } from './apac-fleet-carrier.repository';

export class ApacFleetCarrierService {
  constructor(private readonly repo: ApacFleetCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ApacFleetCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Apac fleet carrier extracts so finance can reconcile. */
export function isApacFleetCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier enriches for the monthly bordereau. */
export function isApacFleetCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reports on when the surveyor report arrives. */
export function isApacFleetCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier extracts for the monthly bordereau. */
export function isApacFleetCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier extracts for the monthly bordereau. */
export function isApacFleetCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier validates for sanction screening. */
export function isApacFleetCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reverses so finance can reconcile. */
export function isApacFleetCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier archives after the broker amends the slip. */
export function isApacFleetCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reverses for the nightly close. */
export function isApacFleetCarrierWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reports on so finance can reconcile. */
export function isApacFleetCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier re-rates for the claims handler queue. */
export function isApacFleetCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier flags for the claims handler queue. */
export function isApacFleetCarrierWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier flags once the treaty year rolls over. */
export function isApacFleetCarrierWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier loads for the quarter-end accrual. */
export function isApacFleetCarrierWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier screens after the broker amends the slip. */
export function isApacFleetCarrierWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

