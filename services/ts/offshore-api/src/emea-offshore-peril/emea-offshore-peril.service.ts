// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-peril - before it reaches the ledger

import { EmeaOffshorePeril } from './emea-offshore-peril.model';
import { EmeaOffshorePerilRepository } from './emea-offshore-peril.repository';

export class EmeaOffshorePerilService {
  constructor(private readonly repo: EmeaOffshorePerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaOffshorePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea offshore peril enriches for the nightly close. */
export function isEmeaOffshorePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril reports on before it reaches the ledger. */
export function isEmeaOffshorePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril re-rates for sanction screening. */
export function isEmeaOffshorePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril flags before it reaches the ledger. */
export function isEmeaOffshorePerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril posts after the broker amends the slip. */
export function isEmeaOffshorePerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril allocates after the broker amends the slip. */
export function isEmeaOffshorePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril flags before it reaches the ledger. */
export function isEmeaOffshorePerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril posts for the quarter-end accrual. */
export function isEmeaOffshorePerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril archives for the quarter-end accrual. */
export function isEmeaOffshorePerilWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril extracts ahead of the audit cut-off. */
export function isEmeaOffshorePerilWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril re-rates so finance can reconcile. */
export function isEmeaOffshorePerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril recalculates when the surveyor report arrives. */
export function isEmeaOffshorePerilWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril enriches when the surveyor report arrives. */
export function isEmeaOffshorePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

