// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-insured - for the monthly bordereau

import { BrokerInsured } from './broker-insured.model';
import { BrokerInsuredRepository } from './broker-insured.repository';

export class BrokerInsuredService {
  constructor(private readonly repo: BrokerInsuredRepository) {}

  async lookup(insuredNo: string): Promise<BrokerInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Broker insured reverses for the nightly close. */
export function isBrokerInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured posts for the monthly bordereau. */
export function isBrokerInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured loads for the claims handler queue. */
export function isBrokerInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker insured archives when the surveyor report arrives. */
export function isBrokerInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured loads so finance can reconcile. */
export function isBrokerInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker insured reconciles once the treaty year rolls over. */
export function isBrokerInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker insured re-rates before it reaches the ledger. */
export function isBrokerInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured reconciles after the broker amends the slip. */
export function isBrokerInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker insured loads for the nightly close. */
export function isBrokerInsuredWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

