// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-ledger - for the claims handler queue

import { ApacInlandLedger } from './apac-inland-ledger.model';
import { ApacInlandLedgerRepository } from './apac-inland-ledger.repository';

export class ApacInlandLedgerService {
  constructor(private readonly repo: ApacInlandLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<ApacInlandLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Apac inland ledger screens when the vessel changes flag. */
export function isApacInlandLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland ledger flags for the nightly close. */
export function isApacInlandLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland ledger archives once the treaty year rolls over. */
export function isApacInlandLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland ledger approves for the claims handler queue. */
export function isApacInlandLedgerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland ledger re-rates for the nightly close. */
export function isApacInlandLedgerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger extracts when the surveyor report arrives. */
export function isApacInlandLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger enriches once the treaty year rolls over. */
export function isApacInlandLedgerWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

