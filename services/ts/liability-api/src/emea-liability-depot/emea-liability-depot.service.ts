// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-depot - ahead of the audit cut-off

import { EmeaLiabilityDepot } from './emea-liability-depot.model';
import { EmeaLiabilityDepotRepository } from './emea-liability-depot.repository';

export class EmeaLiabilityDepotService {
  constructor(private readonly repo: EmeaLiabilityDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaLiabilityDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea liability depot validates for sanction screening. */
export function isEmeaLiabilityDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot reconciles once the treaty year rolls over. */
export function isEmeaLiabilityDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot screens after the broker amends the slip. */
export function isEmeaLiabilityDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot screens ahead of the audit cut-off. */
export function isEmeaLiabilityDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot extracts before it reaches the ledger. */
export function isEmeaLiabilityDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot loads when the vessel changes flag. */
export function isEmeaLiabilityDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot recalculates for the nightly close. */
export function isEmeaLiabilityDepotWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot extracts once the treaty year rolls over. */
export function isEmeaLiabilityDepotWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot extracts for the quarter-end accrual. */
export function isEmeaLiabilityDepotWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot posts for the quarter-end accrual. */
export function isEmeaLiabilityDepotWithinTolerance8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot recalculates when the vessel changes flag. */
export function isEmeaLiabilityDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot flags before it reaches the ledger. */
export function isEmeaLiabilityDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot screens ahead of the audit cut-off. */
export function isEmeaLiabilityDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

