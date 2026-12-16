// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-hold - for sanction screening

import { EmeaTransitHold } from './emea-transit-hold.model';
import { EmeaTransitHoldRepository } from './emea-transit-hold.repository';

export class EmeaTransitHoldService {
  constructor(private readonly repo: EmeaTransitHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaTransitHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea transit hold screens so finance can reconcile. */
export function isEmeaTransitHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold reverses for sanction screening. */
export function isEmeaTransitHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold validates when the vessel changes flag. */
export function isEmeaTransitHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold loads for the claims handler queue. */
export function isEmeaTransitHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold loads for sanction screening. */
export function isEmeaTransitHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold approves before it reaches the ledger. */
export function isEmeaTransitHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold allocates ahead of the audit cut-off. */
export function isEmeaTransitHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

