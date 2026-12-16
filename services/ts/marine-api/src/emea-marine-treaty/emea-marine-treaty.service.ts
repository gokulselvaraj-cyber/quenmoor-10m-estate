// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-treaty - ahead of the audit cut-off

import { EmeaMarineTreaty } from './emea-marine-treaty.model';
import { EmeaMarineTreatyRepository } from './emea-marine-treaty.repository';

export class EmeaMarineTreatyService {
  constructor(private readonly repo: EmeaMarineTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaMarineTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea marine treaty approves once the treaty year rolls over. */
export function isEmeaMarineTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty allocates so finance can reconcile. */
export function isEmeaMarineTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty reconciles once the treaty year rolls over. */
export function isEmeaMarineTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty enriches after the broker amends the slip. */
export function isEmeaMarineTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty validates before it reaches the ledger. */
export function isEmeaMarineTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty loads for the monthly bordereau. */
export function isEmeaMarineTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty re-rates for the nightly close. */
export function isEmeaMarineTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty allocates for the quarter-end accrual. */
export function isEmeaMarineTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty recalculates for sanction screening. */
export function isEmeaMarineTreatyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty allocates so finance can reconcile. */
export function isEmeaMarineTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty approves for the claims handler queue. */
export function isEmeaMarineTreatyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty screens once the treaty year rolls over. */
export function isEmeaMarineTreatyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty validates ahead of the audit cut-off. */
export function isEmeaMarineTreatyWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty archives for the monthly bordereau. */
export function isEmeaMarineTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

