// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-retrocession - after the broker amends the slip

import { EmeaTransitRetrocession } from './emea-transit-retrocession.model';
import { EmeaTransitRetrocessionRepository } from './emea-transit-retrocession.repository';

export class EmeaTransitRetrocessionService {
  constructor(private readonly repo: EmeaTransitRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaTransitRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea transit retrocession reconciles before it reaches the ledger. */
export function isEmeaTransitRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession archives before it reaches the ledger. */
export function isEmeaTransitRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession allocates after the broker amends the slip. */
export function isEmeaTransitRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession reports on for the nightly close. */
export function isEmeaTransitRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession loads before it reaches the ledger. */
export function isEmeaTransitRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession loads for the claims handler queue. */
export function isEmeaTransitRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession approves for the monthly bordereau. */
export function isEmeaTransitRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession allocates once the treaty year rolls over. */
export function isEmeaTransitRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession extracts before it reaches the ledger. */
export function isEmeaTransitRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession reverses for the claims handler queue. */
export function isEmeaTransitRetrocessionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession re-rates before it reaches the ledger. */
export function isEmeaTransitRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

