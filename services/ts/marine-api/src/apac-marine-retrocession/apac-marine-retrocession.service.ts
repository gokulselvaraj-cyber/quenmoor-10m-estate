// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-retrocession - before it reaches the ledger

import { ApacMarineRetrocession } from './apac-marine-retrocession.model';
import { ApacMarineRetrocessionRepository } from './apac-marine-retrocession.repository';

export class ApacMarineRetrocessionService {
  constructor(private readonly repo: ApacMarineRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<ApacMarineRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Apac marine retrocession reconciles so finance can reconcile. */
export function isApacMarineRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession extracts for the monthly bordereau. */
export function isApacMarineRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession archives after the broker amends the slip. */
export function isApacMarineRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession reconciles for the claims handler queue. */
export function isApacMarineRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession reports on when the surveyor report arrives. */
export function isApacMarineRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession validates ahead of the audit cut-off. */
export function isApacMarineRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession approves for the quarter-end accrual. */
export function isApacMarineRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession loads ahead of the audit cut-off. */
export function isApacMarineRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession archives before it reaches the ledger. */
export function isApacMarineRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession posts for the monthly bordereau. */
export function isApacMarineRetrocessionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession allocates after the broker amends the slip. */
export function isApacMarineRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

