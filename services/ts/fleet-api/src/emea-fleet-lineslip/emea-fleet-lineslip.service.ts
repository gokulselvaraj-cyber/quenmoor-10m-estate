// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-lineslip - before it reaches the ledger

import { EmeaFleetLineslip } from './emea-fleet-lineslip.model';
import { EmeaFleetLineslipRepository } from './emea-fleet-lineslip.repository';

export class EmeaFleetLineslipService {
  constructor(private readonly repo: EmeaFleetLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaFleetLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea fleet lineslip screens once the treaty year rolls over. */
export function isEmeaFleetLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip flags for the nightly close. */
export function isEmeaFleetLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip validates so finance can reconcile. */
export function isEmeaFleetLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip loads for the monthly bordereau. */
export function isEmeaFleetLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip screens for the claims handler queue. */
export function isEmeaFleetLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip extracts for the quarter-end accrual. */
export function isEmeaFleetLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip reverses before it reaches the ledger. */
export function isEmeaFleetLineslipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip validates ahead of the audit cut-off. */
export function isEmeaFleetLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip recalculates when the vessel changes flag. */
export function isEmeaFleetLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

