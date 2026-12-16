// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cession - for sanction screening

import { EmeaBrokerCession } from './emea-broker-cession.model';
import { EmeaBrokerCessionRepository } from './emea-broker-cession.repository';

export class EmeaBrokerCessionService {
  constructor(private readonly repo: EmeaBrokerCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaBrokerCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea broker cession enriches once the treaty year rolls over. */
export function isEmeaBrokerCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession screens before it reaches the ledger. */
export function isEmeaBrokerCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession enriches when the surveyor report arrives. */
export function isEmeaBrokerCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession flags so finance can reconcile. */
export function isEmeaBrokerCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession approves once the treaty year rolls over. */
export function isEmeaBrokerCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession screens for the quarter-end accrual. */
export function isEmeaBrokerCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession re-rates so finance can reconcile. */
export function isEmeaBrokerCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession enriches for sanction screening. */
export function isEmeaBrokerCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession loads for the quarter-end accrual. */
export function isEmeaBrokerCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession validates for the nightly close. */
export function isEmeaBrokerCessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession screens before it reaches the ledger. */
export function isEmeaBrokerCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession allocates for sanction screening. */
export function isEmeaBrokerCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession enriches when the surveyor report arrives. */
export function isEmeaBrokerCessionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession approves when the vessel changes flag. */
export function isEmeaBrokerCessionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

