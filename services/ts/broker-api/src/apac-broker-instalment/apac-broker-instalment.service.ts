// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-instalment - before it reaches the ledger

import { ApacBrokerInstalment } from './apac-broker-instalment.model';
import { ApacBrokerInstalmentRepository } from './apac-broker-instalment.repository';

export class ApacBrokerInstalmentService {
  constructor(private readonly repo: ApacBrokerInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ApacBrokerInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Apac broker instalment posts after the broker amends the slip. */
export function isApacBrokerInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment enriches before it reaches the ledger. */
export function isApacBrokerInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment reverses ahead of the audit cut-off. */
export function isApacBrokerInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment enriches when the vessel changes flag. */
export function isApacBrokerInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker instalment reports on ahead of the audit cut-off. */
export function isApacBrokerInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker instalment allocates after the broker amends the slip. */
export function isApacBrokerInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment validates for the monthly bordereau. */
export function isApacBrokerInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment archives so finance can reconcile. */
export function isApacBrokerInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment extracts when the vessel changes flag. */
export function isApacBrokerInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment archives for sanction screening. */
export function isApacBrokerInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker instalment reconciles ahead of the audit cut-off. */
export function isApacBrokerInstalmentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment allocates for sanction screening. */
export function isApacBrokerInstalmentWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

