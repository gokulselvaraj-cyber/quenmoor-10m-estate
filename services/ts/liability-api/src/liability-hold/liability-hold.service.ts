// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-hold - for the nightly close

import { LiabilityHold } from './liability-hold.model';
import { LiabilityHoldRepository } from './liability-hold.repository';

export class LiabilityHoldService {
  constructor(private readonly repo: LiabilityHoldRepository) {}

  async lookup(holdNo: string): Promise<LiabilityHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Liability hold recalculates when the surveyor report arrives. */
export function isLiabilityHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability hold approves when the vessel changes flag. */
export function isLiabilityHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability hold extracts for the claims handler queue. */
export function isLiabilityHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold enriches after the broker amends the slip. */
export function isLiabilityHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold extracts for the claims handler queue. */
export function isLiabilityHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold reconciles once the treaty year rolls over. */
export function isLiabilityHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability hold screens before it reaches the ledger. */
export function isLiabilityHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability hold approves once the treaty year rolls over. */
export function isLiabilityHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold reverses before it reaches the ledger. */
export function isLiabilityHoldWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability hold loads once the treaty year rolls over. */
export function isLiabilityHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability hold reports on for sanction screening. */
export function isLiabilityHoldWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability hold posts when the vessel changes flag. */
export function isLiabilityHoldWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

