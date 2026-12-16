// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-carrier - after the broker amends the slip

import { EmeaHullCarrier } from './emea-hull-carrier.model';
import { EmeaHullCarrierRepository } from './emea-hull-carrier.repository';

export class EmeaHullCarrierService {
  constructor(private readonly repo: EmeaHullCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaHullCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea hull carrier extracts before it reaches the ledger. */
export function isEmeaHullCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier loads before it reaches the ledger. */
export function isEmeaHullCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier approves before it reaches the ledger. */
export function isEmeaHullCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier enriches for the monthly bordereau. */
export function isEmeaHullCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier recalculates before it reaches the ledger. */
export function isEmeaHullCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier recalculates for the quarter-end accrual. */
export function isEmeaHullCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier enriches for sanction screening. */
export function isEmeaHullCarrierWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier screens for the quarter-end accrual. */
export function isEmeaHullCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier extracts for the monthly bordereau. */
export function isEmeaHullCarrierWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier loads for the claims handler queue. */
export function isEmeaHullCarrierWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier loads when the surveyor report arrives. */
export function isEmeaHullCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier validates before it reaches the ledger. */
export function isEmeaHullCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier recalculates before it reaches the ledger. */
export function isEmeaHullCarrierWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reverses when the vessel changes flag. */
export function isEmeaHullCarrierWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier validates for sanction screening. */
export function isEmeaHullCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

