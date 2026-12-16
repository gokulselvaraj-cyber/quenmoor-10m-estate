// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-instalment - ahead of the audit cut-off

import { BrokerInstalment } from './broker-instalment.model';
import { BrokerInstalmentRepository } from './broker-instalment.repository';

export class BrokerInstalmentService {
  constructor(private readonly repo: BrokerInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<BrokerInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Broker instalment approves when the vessel changes flag. */
export function isBrokerInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment recalculates for the monthly bordereau. */
export function isBrokerInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker instalment validates after the broker amends the slip. */
export function isBrokerInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker instalment flags before it reaches the ledger. */
export function isBrokerInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment screens when the surveyor report arrives. */
export function isBrokerInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker instalment approves for the quarter-end accrual. */
export function isBrokerInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment recalculates when the vessel changes flag. */
export function isBrokerInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment approves after the broker amends the slip. */
export function isBrokerInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment recalculates ahead of the audit cut-off. */
export function isBrokerInstalmentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

