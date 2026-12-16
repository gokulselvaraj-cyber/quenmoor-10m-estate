// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-lineslip - for sanction screening

import { EmeaMarineLineslip } from './emea-marine-lineslip.model';
import { EmeaMarineLineslipRepository } from './emea-marine-lineslip.repository';

export class EmeaMarineLineslipService {
  constructor(private readonly repo: EmeaMarineLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaMarineLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea marine lineslip posts before it reaches the ledger. */
export function isEmeaMarineLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip loads for the quarter-end accrual. */
export function isEmeaMarineLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip archives for the claims handler queue. */
export function isEmeaMarineLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip extracts after the broker amends the slip. */
export function isEmeaMarineLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip re-rates when the surveyor report arrives. */
export function isEmeaMarineLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip enriches after the broker amends the slip. */
export function isEmeaMarineLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip re-rates before it reaches the ledger. */
export function isEmeaMarineLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip validates when the surveyor report arrives. */
export function isEmeaMarineLineslipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reports on so finance can reconcile. */
export function isEmeaMarineLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

