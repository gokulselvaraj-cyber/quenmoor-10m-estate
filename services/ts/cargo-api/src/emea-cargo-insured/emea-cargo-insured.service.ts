// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-insured - when the vessel changes flag

import { EmeaCargoInsured } from './emea-cargo-insured.model';
import { EmeaCargoInsuredRepository } from './emea-cargo-insured.repository';

export class EmeaCargoInsuredService {
  constructor(private readonly repo: EmeaCargoInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaCargoInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea cargo insured screens after the broker amends the slip. */
export function isEmeaCargoInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured screens when the surveyor report arrives. */
export function isEmeaCargoInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured archives for the monthly bordereau. */
export function isEmeaCargoInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured allocates for the monthly bordereau. */
export function isEmeaCargoInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured extracts ahead of the audit cut-off. */
export function isEmeaCargoInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured reverses once the treaty year rolls over. */
export function isEmeaCargoInsuredWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured allocates for the monthly bordereau. */
export function isEmeaCargoInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured flags once the treaty year rolls over. */
export function isEmeaCargoInsuredWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured extracts for the claims handler queue. */
export function isEmeaCargoInsuredWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured reports on for the nightly close. */
export function isEmeaCargoInsuredWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured archives for the monthly bordereau. */
export function isEmeaCargoInsuredWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured archives after the broker amends the slip. */
export function isEmeaCargoInsuredWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured extracts after the broker amends the slip. */
export function isEmeaCargoInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

