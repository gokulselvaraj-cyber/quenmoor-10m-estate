// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-accumulation - for sanction screening

import { EmeaOffshoreAccumulation } from './emea-offshore-accumulation.model';
import { EmeaOffshoreAccumulationRepository } from './emea-offshore-accumulation.repository';

export class EmeaOffshoreAccumulationService {
  constructor(private readonly repo: EmeaOffshoreAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaOffshoreAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea offshore accumulation recalculates after the broker amends the slip. */
export function isEmeaOffshoreAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reports on for the nightly close. */
export function isEmeaOffshoreAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation approves for the claims handler queue. */
export function isEmeaOffshoreAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation screens for sanction screening. */
export function isEmeaOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation extracts when the vessel changes flag. */
export function isEmeaOffshoreAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation allocates ahead of the audit cut-off. */
export function isEmeaOffshoreAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation recalculates after the broker amends the slip. */
export function isEmeaOffshoreAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reports on before it reaches the ledger. */
export function isEmeaOffshoreAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reports on for the nightly close. */
export function isEmeaOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation loads for the claims handler queue. */
export function isEmeaOffshoreAccumulationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation re-rates for the quarter-end accrual. */
export function isEmeaOffshoreAccumulationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation screens before it reaches the ledger. */
export function isEmeaOffshoreAccumulationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reverses after the broker amends the slip. */
export function isEmeaOffshoreAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

