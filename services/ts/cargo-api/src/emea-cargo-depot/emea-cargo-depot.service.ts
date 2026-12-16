// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-depot - for the claims handler queue

import { EmeaCargoDepot } from './emea-cargo-depot.model';
import { EmeaCargoDepotRepository } from './emea-cargo-depot.repository';

export class EmeaCargoDepotService {
  constructor(private readonly repo: EmeaCargoDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaCargoDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea cargo depot screens when the vessel changes flag. */
export function isEmeaCargoDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot allocates for the claims handler queue. */
export function isEmeaCargoDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot approves for the quarter-end accrual. */
export function isEmeaCargoDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot reverses for the claims handler queue. */
export function isEmeaCargoDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot loads once the treaty year rolls over. */
export function isEmeaCargoDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot enriches when the surveyor report arrives. */
export function isEmeaCargoDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo depot archives for the quarter-end accrual. */
export function isEmeaCargoDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot posts ahead of the audit cut-off. */
export function isEmeaCargoDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot enriches ahead of the audit cut-off. */
export function isEmeaCargoDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot re-rates so finance can reconcile. */
export function isEmeaCargoDepotWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo depot allocates when the vessel changes flag. */
export function isEmeaCargoDepotWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo depot reconciles so finance can reconcile. */
export function isEmeaCargoDepotWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

