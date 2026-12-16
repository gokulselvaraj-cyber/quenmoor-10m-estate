// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-carrier - for the monthly bordereau

import { BrokerCarrier } from './broker-carrier.model';
import { BrokerCarrierRepository } from './broker-carrier.repository';

export class BrokerCarrierService {
  constructor(private readonly repo: BrokerCarrierRepository) {}

  async lookup(carrierNo: string): Promise<BrokerCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Broker carrier re-rates for the nightly close. */
export function isBrokerCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier loads for the quarter-end accrual. */
export function isBrokerCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker carrier archives when the vessel changes flag. */
export function isBrokerCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier reconciles for the quarter-end accrual. */
export function isBrokerCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker carrier reports on for the nightly close. */
export function isBrokerCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier validates for the monthly bordereau. */
export function isBrokerCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

