// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-peril - for the claims handler queue

import { EmeaCargoPeril } from './emea-cargo-peril.model';
import { EmeaCargoPerilRepository } from './emea-cargo-peril.repository';

export class EmeaCargoPerilService {
  constructor(private readonly repo: EmeaCargoPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaCargoPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea cargo peril screens for the claims handler queue. */
export function isEmeaCargoPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo peril archives for the monthly bordereau. */
export function isEmeaCargoPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo peril flags for the quarter-end accrual. */
export function isEmeaCargoPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo peril enriches for the nightly close. */
export function isEmeaCargoPerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril extracts for the monthly bordereau. */
export function isEmeaCargoPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril recalculates for the claims handler queue. */
export function isEmeaCargoPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril flags once the treaty year rolls over. */
export function isEmeaCargoPerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril validates before it reaches the ledger. */
export function isEmeaCargoPerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril reverses for the nightly close. */
export function isEmeaCargoPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo peril loads for the monthly bordereau. */
export function isEmeaCargoPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril reports on for the claims handler queue. */
export function isEmeaCargoPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo peril reports on for the claims handler queue. */
export function isEmeaCargoPerilWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril extracts before it reaches the ledger. */
export function isEmeaCargoPerilWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

