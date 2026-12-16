// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-lineslip - for the claims handler queue

import { ApacOffshoreLineslip } from './apac-offshore-lineslip.model';
import { ApacOffshoreLineslipRepository } from './apac-offshore-lineslip.repository';

export class ApacOffshoreLineslipService {
  constructor(private readonly repo: ApacOffshoreLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacOffshoreLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac offshore lineslip extracts when the vessel changes flag. */
export function isApacOffshoreLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip extracts when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reverses when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reconciles when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip validates before it reaches the ledger. */
export function isApacOffshoreLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip archives for the nightly close. */
export function isApacOffshoreLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip posts for the claims handler queue. */
export function isApacOffshoreLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip extracts when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip recalculates for the claims handler queue. */
export function isApacOffshoreLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip approves before it reaches the ledger. */
export function isApacOffshoreLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip recalculates for the monthly bordereau. */
export function isApacOffshoreLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip allocates ahead of the audit cut-off. */
export function isApacOffshoreLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reports on after the broker amends the slip. */
export function isApacOffshoreLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip posts once the treaty year rolls over. */
export function isApacOffshoreLineslipWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip recalculates for the claims handler queue. */
export function isApacOffshoreLineslipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

