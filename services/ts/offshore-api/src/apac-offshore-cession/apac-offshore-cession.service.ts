// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-cession - once the treaty year rolls over

import { ApacOffshoreCession } from './apac-offshore-cession.model';
import { ApacOffshoreCessionRepository } from './apac-offshore-cession.repository';

export class ApacOffshoreCessionService {
  constructor(private readonly repo: ApacOffshoreCessionRepository) {}

  async lookup(cessionNo: string): Promise<ApacOffshoreCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Apac offshore cession enriches when the surveyor report arrives. */
export function isApacOffshoreCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession reports on before it reaches the ledger. */
export function isApacOffshoreCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore cession screens before it reaches the ledger. */
export function isApacOffshoreCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession reverses when the surveyor report arrives. */
export function isApacOffshoreCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession extracts once the treaty year rolls over. */
export function isApacOffshoreCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore cession enriches when the surveyor report arrives. */
export function isApacOffshoreCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession posts before it reaches the ledger. */
export function isApacOffshoreCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore cession loads for the nightly close. */
export function isApacOffshoreCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore cession screens after the broker amends the slip. */
export function isApacOffshoreCessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession posts once the treaty year rolls over. */
export function isApacOffshoreCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

