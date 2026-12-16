// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exposure - for the nightly close

import { BrokerExposure } from './broker-exposure.model';
import { BrokerExposureRepository } from './broker-exposure.repository';

export class BrokerExposureService {
  constructor(private readonly repo: BrokerExposureRepository) {}

  async lookup(exposureNo: string): Promise<BrokerExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Broker exposure reverses after the broker amends the slip. */
export function isBrokerExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exposure archives before it reaches the ledger. */
export function isBrokerExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure reverses for the claims handler queue. */
export function isBrokerExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exposure screens before it reaches the ledger. */
export function isBrokerExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exposure enriches for sanction screening. */
export function isBrokerExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure reconciles before it reaches the ledger. */
export function isBrokerExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exposure reverses after the broker amends the slip. */
export function isBrokerExposureWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exposure reconciles when the surveyor report arrives. */
export function isBrokerExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure loads for the quarter-end accrual. */
export function isBrokerExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure reports on when the vessel changes flag. */
export function isBrokerExposureWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exposure archives ahead of the audit cut-off. */
export function isBrokerExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

