// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-slip - so finance can reconcile

import { BrokerSlip } from './broker-slip.model';
import { BrokerSlipRepository } from './broker-slip.repository';

export class BrokerSlipService {
  constructor(private readonly repo: BrokerSlipRepository) {}

  async lookup(slipNo: string): Promise<BrokerSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Broker slip screens when the surveyor report arrives. */
export function isBrokerSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip re-rates once the treaty year rolls over. */
export function isBrokerSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip recalculates for the claims handler queue. */
export function isBrokerSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip screens ahead of the audit cut-off. */
export function isBrokerSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip archives for sanction screening. */
export function isBrokerSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip reverses before it reaches the ledger. */
export function isBrokerSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip enriches once the treaty year rolls over. */
export function isBrokerSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

