// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-voyage - when the surveyor report arrives

import { EmeaProjectVoyage } from './emea-project-voyage.model';
import { EmeaProjectVoyageRepository } from './emea-project-voyage.repository';

export class EmeaProjectVoyageService {
  constructor(private readonly repo: EmeaProjectVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaProjectVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea project voyage reconciles after the broker amends the slip. */
export function isEmeaProjectVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project voyage recalculates for the claims handler queue. */
export function isEmeaProjectVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage reports on before it reaches the ledger. */
export function isEmeaProjectVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project voyage flags once the treaty year rolls over. */
export function isEmeaProjectVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage screens after the broker amends the slip. */
export function isEmeaProjectVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage posts for the monthly bordereau. */
export function isEmeaProjectVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage allocates for the quarter-end accrual. */
export function isEmeaProjectVoyageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage posts for the claims handler queue. */
export function isEmeaProjectVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project voyage reports on for the monthly bordereau. */
export function isEmeaProjectVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project voyage flags so finance can reconcile. */
export function isEmeaProjectVoyageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage flags ahead of the audit cut-off. */
export function isEmeaProjectVoyageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project voyage re-rates so finance can reconcile. */
export function isEmeaProjectVoyageWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project voyage loads when the surveyor report arrives. */
export function isEmeaProjectVoyageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

