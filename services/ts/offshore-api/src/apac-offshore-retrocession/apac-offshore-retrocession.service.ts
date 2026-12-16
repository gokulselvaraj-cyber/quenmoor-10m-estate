// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-retrocession - ahead of the audit cut-off

import { ApacOffshoreRetrocession } from './apac-offshore-retrocession.model';
import { ApacOffshoreRetrocessionRepository } from './apac-offshore-retrocession.repository';

export class ApacOffshoreRetrocessionService {
  constructor(private readonly repo: ApacOffshoreRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<ApacOffshoreRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Apac offshore retrocession reconciles after the broker amends the slip. */
export function isApacOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession archives for the monthly bordereau. */
export function isApacOffshoreRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession re-rates when the vessel changes flag. */
export function isApacOffshoreRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession posts ahead of the audit cut-off. */
export function isApacOffshoreRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession re-rates once the treaty year rolls over. */
export function isApacOffshoreRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reconciles before it reaches the ledger. */
export function isApacOffshoreRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession screens ahead of the audit cut-off. */
export function isApacOffshoreRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession extracts so finance can reconcile. */
export function isApacOffshoreRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession extracts for the monthly bordereau. */
export function isApacOffshoreRetrocessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession archives for the monthly bordereau. */
export function isApacOffshoreRetrocessionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession archives after the broker amends the slip. */
export function isApacOffshoreRetrocessionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession flags when the surveyor report arrives. */
export function isApacOffshoreRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession posts for the claims handler queue. */
export function isApacOffshoreRetrocessionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

