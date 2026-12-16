// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-accumulation - ahead of the audit cut-off

import { CargoAccumulation } from './cargo-accumulation.model';
import { CargoAccumulationRepository } from './cargo-accumulation.repository';

export class CargoAccumulationService {
  constructor(private readonly repo: CargoAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<CargoAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Cargo accumulation reports on once the treaty year rolls over. */
export function isCargoAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation archives ahead of the audit cut-off. */
export function isCargoAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation reports on for the claims handler queue. */
export function isCargoAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo accumulation reverses so finance can reconcile. */
export function isCargoAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation validates when the vessel changes flag. */
export function isCargoAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation posts for the quarter-end accrual. */
export function isCargoAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo accumulation reverses for the quarter-end accrual. */
export function isCargoAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo accumulation loads for the claims handler queue. */
export function isCargoAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo accumulation posts for the claims handler queue. */
export function isCargoAccumulationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo accumulation allocates when the vessel changes flag. */
export function isCargoAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

