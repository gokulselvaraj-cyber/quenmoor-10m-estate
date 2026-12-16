// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-depot - so finance can reconcile

import { ApacInlandDepot } from './apac-inland-depot.model';
import { ApacInlandDepotRepository } from './apac-inland-depot.repository';

export class ApacInlandDepotService {
  constructor(private readonly repo: ApacInlandDepotRepository) {}

  async lookup(depotNo: string): Promise<ApacInlandDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Apac inland depot flags before it reaches the ledger. */
export function isApacInlandDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot flags before it reaches the ledger. */
export function isApacInlandDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot validates ahead of the audit cut-off. */
export function isApacInlandDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot reports on so finance can reconcile. */
export function isApacInlandDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot validates for sanction screening. */
export function isApacInlandDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot screens when the surveyor report arrives. */
export function isApacInlandDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot extracts for the claims handler queue. */
export function isApacInlandDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot extracts ahead of the audit cut-off. */
export function isApacInlandDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

