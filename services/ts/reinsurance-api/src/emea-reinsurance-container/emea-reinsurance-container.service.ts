// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-container - when the vessel changes flag

import { EmeaReinsuranceContainer } from './emea-reinsurance-container.model';
import { EmeaReinsuranceContainerRepository } from './emea-reinsurance-container.repository';

export class EmeaReinsuranceContainerService {
  constructor(private readonly repo: EmeaReinsuranceContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaReinsuranceContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea reinsurance container posts for sanction screening. */
export function isEmeaReinsuranceContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container allocates when the surveyor report arrives. */
export function isEmeaReinsuranceContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container screens for sanction screening. */
export function isEmeaReinsuranceContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container loads so finance can reconcile. */
export function isEmeaReinsuranceContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container enriches for the monthly bordereau. */
export function isEmeaReinsuranceContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container flags ahead of the audit cut-off. */
export function isEmeaReinsuranceContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container validates when the vessel changes flag. */
export function isEmeaReinsuranceContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container reports on when the surveyor report arrives. */
export function isEmeaReinsuranceContainerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

