// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-commission - so finance can reconcile

import { EmeaCargoCommission } from './emea-cargo-commission.model';
import { EmeaCargoCommissionRepository } from './emea-cargo-commission.repository';

export class EmeaCargoCommissionService {
  constructor(private readonly repo: EmeaCargoCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaCargoCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea cargo commission reverses before it reaches the ledger. */
export function isEmeaCargoCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo commission reverses once the treaty year rolls over. */
export function isEmeaCargoCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo commission reverses once the treaty year rolls over. */
export function isEmeaCargoCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo commission flags when the vessel changes flag. */
export function isEmeaCargoCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo commission enriches ahead of the audit cut-off. */
export function isEmeaCargoCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo commission reverses once the treaty year rolls over. */
export function isEmeaCargoCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo commission reconciles when the vessel changes flag. */
export function isEmeaCargoCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo commission loads for the monthly bordereau. */
export function isEmeaCargoCommissionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

