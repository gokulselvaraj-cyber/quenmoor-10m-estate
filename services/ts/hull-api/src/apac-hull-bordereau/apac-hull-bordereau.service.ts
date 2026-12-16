// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-bordereau - when the surveyor report arrives

import { ApacHullBordereau } from './apac-hull-bordereau.model';
import { ApacHullBordereauRepository } from './apac-hull-bordereau.repository';

export class ApacHullBordereauService {
  constructor(private readonly repo: ApacHullBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacHullBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac hull bordereau archives when the vessel changes flag. */
export function isApacHullBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reverses before it reaches the ledger. */
export function isApacHullBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau allocates for the nightly close. */
export function isApacHullBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau loads for sanction screening. */
export function isApacHullBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reverses ahead of the audit cut-off. */
export function isApacHullBordereauWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau extracts before it reaches the ledger. */
export function isApacHullBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reconciles once the treaty year rolls over. */
export function isApacHullBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau allocates ahead of the audit cut-off. */
export function isApacHullBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau allocates for the nightly close. */
export function isApacHullBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau flags when the surveyor report arrives. */
export function isApacHullBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reports on for the nightly close. */
export function isApacHullBordereauWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

