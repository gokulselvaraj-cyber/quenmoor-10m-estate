// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-lineslip - when the surveyor report arrives

import { EmeaCargoLineslip } from './emea-cargo-lineslip.model';
import { EmeaCargoLineslipRepository } from './emea-cargo-lineslip.repository';

export class EmeaCargoLineslipService {
  constructor(private readonly repo: EmeaCargoLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaCargoLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea cargo lineslip screens for the claims handler queue. */
export function isEmeaCargoLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip enriches when the surveyor report arrives. */
export function isEmeaCargoLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip screens for the nightly close. */
export function isEmeaCargoLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip enriches so finance can reconcile. */
export function isEmeaCargoLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip extracts when the surveyor report arrives. */
export function isEmeaCargoLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip extracts once the treaty year rolls over. */
export function isEmeaCargoLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip posts once the treaty year rolls over. */
export function isEmeaCargoLineslipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

