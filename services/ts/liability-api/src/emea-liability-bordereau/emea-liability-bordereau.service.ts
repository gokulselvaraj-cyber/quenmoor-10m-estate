// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-bordereau - before it reaches the ledger

import { EmeaLiabilityBordereau } from './emea-liability-bordereau.model';
import { EmeaLiabilityBordereauRepository } from './emea-liability-bordereau.repository';

export class EmeaLiabilityBordereauService {
  constructor(private readonly repo: EmeaLiabilityBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaLiabilityBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea liability bordereau allocates so finance can reconcile. */
export function isEmeaLiabilityBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau validates after the broker amends the slip. */
export function isEmeaLiabilityBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau flags after the broker amends the slip. */
export function isEmeaLiabilityBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau archives when the surveyor report arrives. */
export function isEmeaLiabilityBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau loads ahead of the audit cut-off. */
export function isEmeaLiabilityBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau reports on for the monthly bordereau. */
export function isEmeaLiabilityBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau enriches before it reaches the ledger. */
export function isEmeaLiabilityBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau flags ahead of the audit cut-off. */
export function isEmeaLiabilityBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

