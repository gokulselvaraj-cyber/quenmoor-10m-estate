// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-voyage - for the monthly bordereau

import { EmeaCargoVoyage } from './emea-cargo-voyage.model';
import { EmeaCargoVoyageRepository } from './emea-cargo-voyage.repository';

export class EmeaCargoVoyageService {
  constructor(private readonly repo: EmeaCargoVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaCargoVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea cargo voyage allocates before it reaches the ledger. */
export function isEmeaCargoVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage recalculates for the claims handler queue. */
export function isEmeaCargoVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage extracts for the claims handler queue. */
export function isEmeaCargoVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage allocates before it reaches the ledger. */
export function isEmeaCargoVoyageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage extracts for the claims handler queue. */
export function isEmeaCargoVoyageWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage approves once the treaty year rolls over. */
export function isEmeaCargoVoyageWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage posts when the vessel changes flag. */
export function isEmeaCargoVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage reconciles once the treaty year rolls over. */
export function isEmeaCargoVoyageWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage screens for the nightly close. */
export function isEmeaCargoVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage posts for sanction screening. */
export function isEmeaCargoVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage extracts for the monthly bordereau. */
export function isEmeaCargoVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo voyage approves for the claims handler queue. */
export function isEmeaCargoVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

