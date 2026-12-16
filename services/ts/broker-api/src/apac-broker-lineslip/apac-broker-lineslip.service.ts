// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-lineslip - for the quarter-end accrual

import { ApacBrokerLineslip } from './apac-broker-lineslip.model';
import { ApacBrokerLineslipRepository } from './apac-broker-lineslip.repository';

export class ApacBrokerLineslipService {
  constructor(private readonly repo: ApacBrokerLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacBrokerLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac broker lineslip screens ahead of the audit cut-off. */
export function isApacBrokerLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip recalculates before it reaches the ledger. */
export function isApacBrokerLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip re-rates so finance can reconcile. */
export function isApacBrokerLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip allocates when the vessel changes flag. */
export function isApacBrokerLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip extracts for sanction screening. */
export function isApacBrokerLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip posts before it reaches the ledger. */
export function isApacBrokerLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip validates when the surveyor report arrives. */
export function isApacBrokerLineslipWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip recalculates ahead of the audit cut-off. */
export function isApacBrokerLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip re-rates for the monthly bordereau. */
export function isApacBrokerLineslipWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip archives for the claims handler queue. */
export function isApacBrokerLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip archives for the quarter-end accrual. */
export function isApacBrokerLineslipWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip archives when the vessel changes flag. */
export function isApacBrokerLineslipWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

