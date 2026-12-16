// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-vessel - for the monthly bordereau

import { ApacBrokerVessel } from './apac-broker-vessel.model';
import { ApacBrokerVesselRepository } from './apac-broker-vessel.repository';

export class ApacBrokerVesselService {
  constructor(private readonly repo: ApacBrokerVesselRepository) {}

  async lookup(vesselNo: string): Promise<ApacBrokerVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Apac broker vessel extracts for the nightly close. */
export function isApacBrokerVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel validates for the quarter-end accrual. */
export function isApacBrokerVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel flags for sanction screening. */
export function isApacBrokerVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reports on ahead of the audit cut-off. */
export function isApacBrokerVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel approves for sanction screening. */
export function isApacBrokerVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel enriches before it reaches the ledger. */
export function isApacBrokerVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel enriches so finance can reconcile. */
export function isApacBrokerVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel approves for the claims handler queue. */
export function isApacBrokerVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reconciles for the quarter-end accrual. */
export function isApacBrokerVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel flags when the vessel changes flag. */
export function isApacBrokerVesselWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reconciles when the surveyor report arrives. */
export function isApacBrokerVesselWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel re-rates so finance can reconcile. */
export function isApacBrokerVesselWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel validates for the nightly close. */
export function isApacBrokerVesselWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

