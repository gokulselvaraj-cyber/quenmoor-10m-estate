// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-salvage - ahead of the audit cut-off

import { ApacInlandSalvage } from './apac-inland-salvage.model';
import { ApacInlandSalvageRepository } from './apac-inland-salvage.repository';

export class ApacInlandSalvageService {
  constructor(private readonly repo: ApacInlandSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacInlandSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac inland salvage archives ahead of the audit cut-off. */
export function isApacInlandSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage posts ahead of the audit cut-off. */
export function isApacInlandSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage reports on so finance can reconcile. */
export function isApacInlandSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland salvage posts for the claims handler queue. */
export function isApacInlandSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland salvage reconciles for the claims handler queue. */
export function isApacInlandSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage flags for sanction screening. */
export function isApacInlandSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage reports on so finance can reconcile. */
export function isApacInlandSalvageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage enriches for the quarter-end accrual. */
export function isApacInlandSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage flags for sanction screening. */
export function isApacInlandSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage enriches so finance can reconcile. */
export function isApacInlandSalvageWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage recalculates when the vessel changes flag. */
export function isApacInlandSalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland salvage archives for the claims handler queue. */
export function isApacInlandSalvageWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland salvage screens so finance can reconcile. */
export function isApacInlandSalvageWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

