// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-rate - ahead of the audit cut-off

import { EmeaCargoRate } from './emea-cargo-rate.model';
import { EmeaCargoRateRepository } from './emea-cargo-rate.repository';

export class EmeaCargoRateService {
  constructor(private readonly repo: EmeaCargoRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaCargoRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea cargo rate enriches for sanction screening. */
export function isEmeaCargoRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate reverses for the monthly bordereau. */
export function isEmeaCargoRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate flags once the treaty year rolls over. */
export function isEmeaCargoRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate archives when the surveyor report arrives. */
export function isEmeaCargoRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo rate flags when the surveyor report arrives. */
export function isEmeaCargoRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo rate archives after the broker amends the slip. */
export function isEmeaCargoRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate re-rates when the surveyor report arrives. */
export function isEmeaCargoRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate posts before it reaches the ledger. */
export function isEmeaCargoRateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate extracts when the vessel changes flag. */
export function isEmeaCargoRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate archives for sanction screening. */
export function isEmeaCargoRateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate approves once the treaty year rolls over. */
export function isEmeaCargoRateWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

