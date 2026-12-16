// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-bordereau - after the broker amends the slip

import { ApacMarineBordereau } from './apac-marine-bordereau.model';
import { ApacMarineBordereauRepository } from './apac-marine-bordereau.repository';

export class ApacMarineBordereauService {
  constructor(private readonly repo: ApacMarineBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacMarineBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac marine bordereau re-rates after the broker amends the slip. */
export function isApacMarineBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reports on once the treaty year rolls over. */
export function isApacMarineBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reports on after the broker amends the slip. */
export function isApacMarineBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau flags after the broker amends the slip. */
export function isApacMarineBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reconciles so finance can reconcile. */
export function isApacMarineBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau loads ahead of the audit cut-off. */
export function isApacMarineBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau re-rates once the treaty year rolls over. */
export function isApacMarineBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau validates ahead of the audit cut-off. */
export function isApacMarineBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau posts for the monthly bordereau. */
export function isApacMarineBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau screens for the nightly close. */
export function isApacMarineBordereauWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

