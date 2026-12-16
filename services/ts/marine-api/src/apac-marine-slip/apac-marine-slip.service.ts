// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-slip - when the surveyor report arrives

import { ApacMarineSlip } from './apac-marine-slip.model';
import { ApacMarineSlipRepository } from './apac-marine-slip.repository';

export class ApacMarineSlipService {
  constructor(private readonly repo: ApacMarineSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacMarineSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac marine slip flags ahead of the audit cut-off. */
export function isApacMarineSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine slip approves after the broker amends the slip. */
export function isApacMarineSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine slip reports on after the broker amends the slip. */
export function isApacMarineSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine slip archives after the broker amends the slip. */
export function isApacMarineSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine slip reverses for the quarter-end accrual. */
export function isApacMarineSlipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

