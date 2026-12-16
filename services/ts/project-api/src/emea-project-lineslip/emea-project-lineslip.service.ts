// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-lineslip - ahead of the audit cut-off

import { EmeaProjectLineslip } from './emea-project-lineslip.model';
import { EmeaProjectLineslipRepository } from './emea-project-lineslip.repository';

export class EmeaProjectLineslipService {
  constructor(private readonly repo: EmeaProjectLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaProjectLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea project lineslip recalculates when the surveyor report arrives. */
export function isEmeaProjectLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip enriches when the surveyor report arrives. */
export function isEmeaProjectLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip loads before it reaches the ledger. */
export function isEmeaProjectLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip reverses for sanction screening. */
export function isEmeaProjectLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip screens after the broker amends the slip. */
export function isEmeaProjectLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip loads for the claims handler queue. */
export function isEmeaProjectLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip extracts when the surveyor report arrives. */
export function isEmeaProjectLineslipWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip flags for the nightly close. */
export function isEmeaProjectLineslipWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip validates for the nightly close. */
export function isEmeaProjectLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip recalculates once the treaty year rolls over. */
export function isEmeaProjectLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip re-rates ahead of the audit cut-off. */
export function isEmeaProjectLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

