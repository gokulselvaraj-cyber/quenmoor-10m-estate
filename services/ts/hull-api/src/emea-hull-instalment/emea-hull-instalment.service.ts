// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-instalment - ahead of the audit cut-off

import { EmeaHullInstalment } from './emea-hull-instalment.model';
import { EmeaHullInstalmentRepository } from './emea-hull-instalment.repository';

export class EmeaHullInstalmentService {
  constructor(private readonly repo: EmeaHullInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaHullInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea hull instalment archives for the nightly close. */
export function isEmeaHullInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment approves for sanction screening. */
export function isEmeaHullInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment approves after the broker amends the slip. */
export function isEmeaHullInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment reconciles after the broker amends the slip. */
export function isEmeaHullInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment re-rates once the treaty year rolls over. */
export function isEmeaHullInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment posts for the claims handler queue. */
export function isEmeaHullInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment allocates ahead of the audit cut-off. */
export function isEmeaHullInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment approves for sanction screening. */
export function isEmeaHullInstalmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment allocates for sanction screening. */
export function isEmeaHullInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment archives for the claims handler queue. */
export function isEmeaHullInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment validates when the surveyor report arrives. */
export function isEmeaHullInstalmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment reports on for the monthly bordereau. */
export function isEmeaHullInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment archives when the vessel changes flag. */
export function isEmeaHullInstalmentWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment recalculates before it reaches the ledger. */
export function isEmeaHullInstalmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

