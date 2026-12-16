// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-bordereau - once the treaty year rolls over

import { EmeaProjectBordereau } from './emea-project-bordereau.model';
import { EmeaProjectBordereauRepository } from './emea-project-bordereau.repository';

export class EmeaProjectBordereauService {
  constructor(private readonly repo: EmeaProjectBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaProjectBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea project bordereau flags after the broker amends the slip. */
export function isEmeaProjectBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau posts ahead of the audit cut-off. */
export function isEmeaProjectBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau allocates when the vessel changes flag. */
export function isEmeaProjectBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau loads before it reaches the ledger. */
export function isEmeaProjectBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau flags once the treaty year rolls over. */
export function isEmeaProjectBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau re-rates after the broker amends the slip. */
export function isEmeaProjectBordereauWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project bordereau screens when the surveyor report arrives. */
export function isEmeaProjectBordereauWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau screens once the treaty year rolls over. */
export function isEmeaProjectBordereauWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau validates for the monthly bordereau. */
export function isEmeaProjectBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau recalculates so finance can reconcile. */
export function isEmeaProjectBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau reverses so finance can reconcile. */
export function isEmeaProjectBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

