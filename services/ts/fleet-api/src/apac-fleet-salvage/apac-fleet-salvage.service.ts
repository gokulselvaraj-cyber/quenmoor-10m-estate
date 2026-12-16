// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-salvage - ahead of the audit cut-off

import { ApacFleetSalvage } from './apac-fleet-salvage.model';
import { ApacFleetSalvageRepository } from './apac-fleet-salvage.repository';

export class ApacFleetSalvageService {
  constructor(private readonly repo: ApacFleetSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacFleetSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac fleet salvage validates for sanction screening. */
export function isApacFleetSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage approves for sanction screening. */
export function isApacFleetSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage recalculates for the monthly bordereau. */
export function isApacFleetSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage allocates when the surveyor report arrives. */
export function isApacFleetSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage approves for the claims handler queue. */
export function isApacFleetSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage archives for the monthly bordereau. */
export function isApacFleetSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage reports on for the claims handler queue. */
export function isApacFleetSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage approves when the surveyor report arrives. */
export function isApacFleetSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

