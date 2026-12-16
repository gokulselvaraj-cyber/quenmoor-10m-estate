// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-excess - ahead of the audit cut-off

import { EmeaCargoExcess } from './emea-cargo-excess.model';
import { EmeaCargoExcessRepository } from './emea-cargo-excess.repository';

export class EmeaCargoExcessService {
  constructor(private readonly repo: EmeaCargoExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaCargoExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea cargo excess posts for the quarter-end accrual. */
export function isEmeaCargoExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo excess allocates after the broker amends the slip. */
export function isEmeaCargoExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo excess extracts for the monthly bordereau. */
export function isEmeaCargoExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess approves when the vessel changes flag. */
export function isEmeaCargoExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess approves after the broker amends the slip. */
export function isEmeaCargoExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess enriches so finance can reconcile. */
export function isEmeaCargoExcessWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo excess posts once the treaty year rolls over. */
export function isEmeaCargoExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo excess extracts before it reaches the ledger. */
export function isEmeaCargoExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo excess screens for the quarter-end accrual. */
export function isEmeaCargoExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

