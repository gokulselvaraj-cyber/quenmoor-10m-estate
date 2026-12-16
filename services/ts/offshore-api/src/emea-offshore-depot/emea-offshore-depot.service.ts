// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-depot - for the nightly close

import { EmeaOffshoreDepot } from './emea-offshore-depot.model';
import { EmeaOffshoreDepotRepository } from './emea-offshore-depot.repository';

export class EmeaOffshoreDepotService {
  constructor(private readonly repo: EmeaOffshoreDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaOffshoreDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea offshore depot posts once the treaty year rolls over. */
export function isEmeaOffshoreDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot flags for the monthly bordereau. */
export function isEmeaOffshoreDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reports on when the vessel changes flag. */
export function isEmeaOffshoreDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot validates ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot archives for the quarter-end accrual. */
export function isEmeaOffshoreDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reverses for the claims handler queue. */
export function isEmeaOffshoreDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reports on for the monthly bordereau. */
export function isEmeaOffshoreDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot posts after the broker amends the slip. */
export function isEmeaOffshoreDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot enriches ahead of the audit cut-off. */
export function isEmeaOffshoreDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot flags when the vessel changes flag. */
export function isEmeaOffshoreDepotWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot extracts when the surveyor report arrives. */
export function isEmeaOffshoreDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot approves for the nightly close. */
export function isEmeaOffshoreDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot recalculates when the surveyor report arrives. */
export function isEmeaOffshoreDepotWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore depot extracts before it reaches the ledger. */
export function isEmeaOffshoreDepotWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore depot posts when the surveyor report arrives. */
export function isEmeaOffshoreDepotWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore depot reconciles for the claims handler queue. */
export function isEmeaOffshoreDepotWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

