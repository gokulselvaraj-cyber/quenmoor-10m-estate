// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-depot - for sanction screening

import { ApacBrokerDepot } from './apac-broker-depot.model';
import { ApacBrokerDepotRepository } from './apac-broker-depot.repository';

export class ApacBrokerDepotService {
  constructor(private readonly repo: ApacBrokerDepotRepository) {}

  async lookup(depotNo: string): Promise<ApacBrokerDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Apac broker depot re-rates for the quarter-end accrual. */
export function isApacBrokerDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot recalculates for sanction screening. */
export function isApacBrokerDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker depot reports on when the surveyor report arrives. */
export function isApacBrokerDepotWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot allocates so finance can reconcile. */
export function isApacBrokerDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot enriches for the monthly bordereau. */
export function isApacBrokerDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot loads before it reaches the ledger. */
export function isApacBrokerDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker depot re-rates for the quarter-end accrual. */
export function isApacBrokerDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot extracts before it reaches the ledger. */
export function isApacBrokerDepotWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot recalculates when the surveyor report arrives. */
export function isApacBrokerDepotWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker depot approves when the surveyor report arrives. */
export function isApacBrokerDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot re-rates so finance can reconcile. */
export function isApacBrokerDepotWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot loads for the claims handler queue. */
export function isApacBrokerDepotWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot recalculates for the claims handler queue. */
export function isApacBrokerDepotWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

