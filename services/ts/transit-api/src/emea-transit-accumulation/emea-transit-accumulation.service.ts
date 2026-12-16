// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-accumulation - when the vessel changes flag

import { EmeaTransitAccumulation } from './emea-transit-accumulation.model';
import { EmeaTransitAccumulationRepository } from './emea-transit-accumulation.repository';

export class EmeaTransitAccumulationService {
  constructor(private readonly repo: EmeaTransitAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaTransitAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea transit accumulation reports on when the surveyor report arrives. */
export function isEmeaTransitAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation re-rates ahead of the audit cut-off. */
export function isEmeaTransitAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation archives for the quarter-end accrual. */
export function isEmeaTransitAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation screens for sanction screening. */
export function isEmeaTransitAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reverses before it reaches the ledger. */
export function isEmeaTransitAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation recalculates when the vessel changes flag. */
export function isEmeaTransitAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation archives for the claims handler queue. */
export function isEmeaTransitAccumulationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reports on for sanction screening. */
export function isEmeaTransitAccumulationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

