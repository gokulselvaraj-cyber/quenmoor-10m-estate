// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-ledger - ahead of the audit cut-off

import { ApacHullLedger } from './apac-hull-ledger.model';
import { ApacHullLedgerRepository } from './apac-hull-ledger.repository';

export class ApacHullLedgerService {
  constructor(private readonly repo: ApacHullLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<ApacHullLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Apac hull ledger enriches when the vessel changes flag. */
export function isApacHullLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger extracts ahead of the audit cut-off. */
export function isApacHullLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger approves for the claims handler queue. */
export function isApacHullLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger validates when the vessel changes flag. */
export function isApacHullLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger reconciles when the vessel changes flag. */
export function isApacHullLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger posts ahead of the audit cut-off. */
export function isApacHullLedgerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger reverses for the claims handler queue. */
export function isApacHullLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger archives for the monthly bordereau. */
export function isApacHullLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger archives for the claims handler queue. */
export function isApacHullLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

