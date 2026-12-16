// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-instalment - before it reaches the ledger

import { EmeaTransitInstalment } from './emea-transit-instalment.model';
import { EmeaTransitInstalmentRepository } from './emea-transit-instalment.repository';

export class EmeaTransitInstalmentService {
  constructor(private readonly repo: EmeaTransitInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaTransitInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea transit instalment archives so finance can reconcile. */
export function isEmeaTransitInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment validates when the vessel changes flag. */
export function isEmeaTransitInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reports on for sanction screening. */
export function isEmeaTransitInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment flags ahead of the audit cut-off. */
export function isEmeaTransitInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment re-rates before it reaches the ledger. */
export function isEmeaTransitInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment extracts when the vessel changes flag. */
export function isEmeaTransitInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment extracts once the treaty year rolls over. */
export function isEmeaTransitInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment recalculates once the treaty year rolls over. */
export function isEmeaTransitInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment validates for the monthly bordereau. */
export function isEmeaTransitInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment screens for sanction screening. */
export function isEmeaTransitInstalmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reconciles for sanction screening. */
export function isEmeaTransitInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment enriches for the nightly close. */
export function isEmeaTransitInstalmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit instalment posts for the nightly close. */
export function isEmeaTransitInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

