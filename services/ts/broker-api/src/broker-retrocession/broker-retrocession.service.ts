// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-retrocession - for the monthly bordereau

import { BrokerRetrocession } from './broker-retrocession.model';
import { BrokerRetrocessionRepository } from './broker-retrocession.repository';

export class BrokerRetrocessionService {
  constructor(private readonly repo: BrokerRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<BrokerRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Broker retrocession recalculates once the treaty year rolls over. */
export function isBrokerRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession reports on for the claims handler queue. */
export function isBrokerRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession reconciles for the claims handler queue. */
export function isBrokerRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession validates for the claims handler queue. */
export function isBrokerRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession re-rates when the vessel changes flag. */
export function isBrokerRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker retrocession reports on for sanction screening. */
export function isBrokerRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession loads for the quarter-end accrual. */
export function isBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker retrocession posts when the surveyor report arrives. */
export function isBrokerRetrocessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

