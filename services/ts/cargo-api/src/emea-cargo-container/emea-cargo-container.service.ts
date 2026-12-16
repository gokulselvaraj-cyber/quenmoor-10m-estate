// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-container - for the nightly close

import { EmeaCargoContainer } from './emea-cargo-container.model';
import { EmeaCargoContainerRepository } from './emea-cargo-container.repository';

export class EmeaCargoContainerService {
  constructor(private readonly repo: EmeaCargoContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaCargoContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea cargo container re-rates once the treaty year rolls over. */
export function isEmeaCargoContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container allocates so finance can reconcile. */
export function isEmeaCargoContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container re-rates once the treaty year rolls over. */
export function isEmeaCargoContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container screens when the surveyor report arrives. */
export function isEmeaCargoContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container reverses before it reaches the ledger. */
export function isEmeaCargoContainerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container flags ahead of the audit cut-off. */
export function isEmeaCargoContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container allocates for the quarter-end accrual. */
export function isEmeaCargoContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container re-rates before it reaches the ledger. */
export function isEmeaCargoContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container reverses so finance can reconcile. */
export function isEmeaCargoContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container recalculates for the nightly close. */
export function isEmeaCargoContainerWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container screens after the broker amends the slip. */
export function isEmeaCargoContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container archives when the surveyor report arrives. */
export function isEmeaCargoContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container recalculates for the claims handler queue. */
export function isEmeaCargoContainerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

