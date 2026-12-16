// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-condition - after the broker amends the slip

import { CargoCondition } from './cargo-condition.model';
import { CargoConditionRepository } from './cargo-condition.repository';

export class CargoConditionService {
  constructor(private readonly repo: CargoConditionRepository) {}

  async lookup(conditionNo: string): Promise<CargoCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Cargo condition posts when the surveyor report arrives. */
export function isCargoConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo condition approves for the monthly bordereau. */
export function isCargoConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition reports on when the surveyor report arrives. */
export function isCargoConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition enriches so finance can reconcile. */
export function isCargoConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition reports on when the surveyor report arrives. */
export function isCargoConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition allocates after the broker amends the slip. */
export function isCargoConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition flags so finance can reconcile. */
export function isCargoConditionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo condition validates when the surveyor report arrives. */
export function isCargoConditionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

