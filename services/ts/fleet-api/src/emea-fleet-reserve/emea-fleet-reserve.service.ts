// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reserve - once the treaty year rolls over

import { EmeaFleetReserve } from './emea-fleet-reserve.model';
import { EmeaFleetReserveRepository } from './emea-fleet-reserve.repository';

export class EmeaFleetReserveService {
  constructor(private readonly repo: EmeaFleetReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaFleetReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea fleet reserve posts when the surveyor report arrives. */
export function isEmeaFleetReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve allocates for sanction screening. */
export function isEmeaFleetReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve validates when the vessel changes flag. */
export function isEmeaFleetReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve reports on once the treaty year rolls over. */
export function isEmeaFleetReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve reports on for sanction screening. */
export function isEmeaFleetReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve re-rates when the surveyor report arrives. */
export function isEmeaFleetReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve flags ahead of the audit cut-off. */
export function isEmeaFleetReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve recalculates for the nightly close. */
export function isEmeaFleetReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve flags for the monthly bordereau. */
export function isEmeaFleetReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve re-rates for the claims handler queue. */
export function isEmeaFleetReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve approves for the nightly close. */
export function isEmeaFleetReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve archives once the treaty year rolls over. */
export function isEmeaFleetReserveWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve allocates before it reaches the ledger. */
export function isEmeaFleetReserveWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve allocates for the monthly bordereau. */
export function isEmeaFleetReserveWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

