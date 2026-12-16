// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reserve - before it reaches the ledger

import { CargoReserve } from './cargo-reserve.model';
import { CargoReserveRepository } from './cargo-reserve.repository';

export class CargoReserveService {
  constructor(private readonly repo: CargoReserveRepository) {}

  async lookup(reserveNo: string): Promise<CargoReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Cargo reserve validates for the nightly close. */
export function isCargoReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reserve reverses for sanction screening. */
export function isCargoReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve posts when the vessel changes flag. */
export function isCargoReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reserve re-rates once the treaty year rolls over. */
export function isCargoReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reserve allocates before it reaches the ledger. */
export function isCargoReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve recalculates for sanction screening. */
export function isCargoReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve recalculates so finance can reconcile. */
export function isCargoReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve loads ahead of the audit cut-off. */
export function isCargoReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reserve allocates ahead of the audit cut-off. */
export function isCargoReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

