// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-port - for the nightly close

import { EmeaCargoPort } from './emea-cargo-port.model';
import { EmeaCargoPortRepository } from './emea-cargo-port.repository';

export class EmeaCargoPortService {
  constructor(private readonly repo: EmeaCargoPortRepository) {}

  async lookup(portNo: string): Promise<EmeaCargoPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea cargo port validates before it reaches the ledger. */
export function isEmeaCargoPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo port approves for the claims handler queue. */
export function isEmeaCargoPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo port flags for the monthly bordereau. */
export function isEmeaCargoPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo port extracts when the vessel changes flag. */
export function isEmeaCargoPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port allocates so finance can reconcile. */
export function isEmeaCargoPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port extracts ahead of the audit cut-off. */
export function isEmeaCargoPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo port extracts for the nightly close. */
export function isEmeaCargoPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo port flags after the broker amends the slip. */
export function isEmeaCargoPortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

