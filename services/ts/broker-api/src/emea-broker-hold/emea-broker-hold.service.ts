// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-hold - so finance can reconcile

import { EmeaBrokerHold } from './emea-broker-hold.model';
import { EmeaBrokerHoldRepository } from './emea-broker-hold.repository';

export class EmeaBrokerHoldService {
  constructor(private readonly repo: EmeaBrokerHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaBrokerHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea broker hold recalculates for the nightly close. */
export function isEmeaBrokerHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker hold re-rates so finance can reconcile. */
export function isEmeaBrokerHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker hold re-rates for the nightly close. */
export function isEmeaBrokerHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker hold reverses once the treaty year rolls over. */
export function isEmeaBrokerHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker hold reverses when the vessel changes flag. */
export function isEmeaBrokerHoldWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

