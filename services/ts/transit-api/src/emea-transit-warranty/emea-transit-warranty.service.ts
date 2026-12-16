// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-warranty - once the treaty year rolls over

import { EmeaTransitWarranty } from './emea-transit-warranty.model';
import { EmeaTransitWarrantyRepository } from './emea-transit-warranty.repository';

export class EmeaTransitWarrantyService {
  constructor(private readonly repo: EmeaTransitWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaTransitWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea transit warranty reverses for the nightly close. */
export function isEmeaTransitWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty recalculates ahead of the audit cut-off. */
export function isEmeaTransitWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty loads before it reaches the ledger. */
export function isEmeaTransitWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty enriches for the claims handler queue. */
export function isEmeaTransitWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty screens when the vessel changes flag. */
export function isEmeaTransitWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty validates when the vessel changes flag. */
export function isEmeaTransitWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty extracts when the surveyor report arrives. */
export function isEmeaTransitWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty enriches before it reaches the ledger. */
export function isEmeaTransitWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty reverses before it reaches the ledger. */
export function isEmeaTransitWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty extracts when the vessel changes flag. */
export function isEmeaTransitWarrantyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

