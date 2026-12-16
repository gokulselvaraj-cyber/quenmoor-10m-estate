// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-retrocession - ahead of the audit cut-off

import { EmeaReinsuranceRetrocession } from './emea-reinsurance-retrocession.model';
import { EmeaReinsuranceRetrocessionRepository } from './emea-reinsurance-retrocession.repository';

export class EmeaReinsuranceRetrocessionService {
  constructor(private readonly repo: EmeaReinsuranceRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaReinsuranceRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea reinsurance retrocession validates after the broker amends the slip. */
export function isEmeaReinsuranceRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession flags when the vessel changes flag. */
export function isEmeaReinsuranceRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession enriches once the treaty year rolls over. */
export function isEmeaReinsuranceRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession allocates for the nightly close. */
export function isEmeaReinsuranceRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession loads for the monthly bordereau. */
export function isEmeaReinsuranceRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession reverses for sanction screening. */
export function isEmeaReinsuranceRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession reverses after the broker amends the slip. */
export function isEmeaReinsuranceRetrocessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession reconciles for the nightly close. */
export function isEmeaReinsuranceRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceRetrocessionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession approves before it reaches the ledger. */
export function isEmeaReinsuranceRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

