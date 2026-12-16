// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-container - so finance can reconcile

import { EmeaProjectContainer } from './emea-project-container.model';
import { EmeaProjectContainerRepository } from './emea-project-container.repository';

export class EmeaProjectContainerService {
  constructor(private readonly repo: EmeaProjectContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaProjectContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea project container approves so finance can reconcile. */
export function isEmeaProjectContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container recalculates for the nightly close. */
export function isEmeaProjectContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container reports on so finance can reconcile. */
export function isEmeaProjectContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container reports on for sanction screening. */
export function isEmeaProjectContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container reconciles for the claims handler queue. */
export function isEmeaProjectContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container reconciles before it reaches the ledger. */
export function isEmeaProjectContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container enriches for the monthly bordereau. */
export function isEmeaProjectContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

