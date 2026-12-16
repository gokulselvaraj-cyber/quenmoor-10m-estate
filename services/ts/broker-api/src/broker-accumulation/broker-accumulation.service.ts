// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-accumulation - once the treaty year rolls over

import { BrokerAccumulation } from './broker-accumulation.model';
import { BrokerAccumulationRepository } from './broker-accumulation.repository';

export class BrokerAccumulationService {
  constructor(private readonly repo: BrokerAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<BrokerAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Broker accumulation recalculates for sanction screening. */
export function isBrokerAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation screens when the surveyor report arrives. */
export function isBrokerAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation reports on for the claims handler queue. */
export function isBrokerAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation reports on for sanction screening. */
export function isBrokerAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation reconciles for sanction screening. */
export function isBrokerAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation extracts ahead of the audit cut-off. */
export function isBrokerAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation enriches for the claims handler queue. */
export function isBrokerAccumulationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation archives for sanction screening. */
export function isBrokerAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation approves when the vessel changes flag. */
export function isBrokerAccumulationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation validates for sanction screening. */
export function isBrokerAccumulationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation re-rates when the vessel changes flag. */
export function isBrokerAccumulationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

