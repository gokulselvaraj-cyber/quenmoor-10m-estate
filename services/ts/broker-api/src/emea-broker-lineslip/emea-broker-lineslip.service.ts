// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-lineslip - for the quarter-end accrual

import { EmeaBrokerLineslip } from './emea-broker-lineslip.model';
import { EmeaBrokerLineslipRepository } from './emea-broker-lineslip.repository';

export class EmeaBrokerLineslipService {
  constructor(private readonly repo: EmeaBrokerLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaBrokerLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea broker lineslip loads for sanction screening. */
export function isEmeaBrokerLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip posts so finance can reconcile. */
export function isEmeaBrokerLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip re-rates when the vessel changes flag. */
export function isEmeaBrokerLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip recalculates for sanction screening. */
export function isEmeaBrokerLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip archives for the quarter-end accrual. */
export function isEmeaBrokerLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip allocates once the treaty year rolls over. */
export function isEmeaBrokerLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip approves for the claims handler queue. */
export function isEmeaBrokerLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip reports on when the surveyor report arrives. */
export function isEmeaBrokerLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip reconciles for the quarter-end accrual. */
export function isEmeaBrokerLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip reverses when the surveyor report arrives. */
export function isEmeaBrokerLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip re-rates for the nightly close. */
export function isEmeaBrokerLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip enriches before it reaches the ledger. */
export function isEmeaBrokerLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

