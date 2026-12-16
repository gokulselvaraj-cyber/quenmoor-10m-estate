// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-recovery - when the vessel changes flag

import { CargoRecovery } from './cargo-recovery.model';
import { CargoRecoveryRepository } from './cargo-recovery.repository';

export class CargoRecoveryService {
  constructor(private readonly repo: CargoRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<CargoRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Cargo recovery flags for sanction screening. */
export function isCargoRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo recovery re-rates when the vessel changes flag. */
export function isCargoRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo recovery re-rates when the surveyor report arrives. */
export function isCargoRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo recovery flags when the surveyor report arrives. */
export function isCargoRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

