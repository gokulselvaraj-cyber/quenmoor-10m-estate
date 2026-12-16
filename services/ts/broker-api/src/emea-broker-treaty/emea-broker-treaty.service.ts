// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-treaty - ahead of the audit cut-off

import { EmeaBrokerTreaty } from './emea-broker-treaty.model';
import { EmeaBrokerTreatyRepository } from './emea-broker-treaty.repository';

export class EmeaBrokerTreatyService {
  constructor(private readonly repo: EmeaBrokerTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaBrokerTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea broker treaty approves for sanction screening. */
export function isEmeaBrokerTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty reports on for the claims handler queue. */
export function isEmeaBrokerTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty allocates before it reaches the ledger. */
export function isEmeaBrokerTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker treaty reverses for the nightly close. */
export function isEmeaBrokerTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker treaty recalculates when the vessel changes flag. */
export function isEmeaBrokerTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty enriches once the treaty year rolls over. */
export function isEmeaBrokerTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty loads ahead of the audit cut-off. */
export function isEmeaBrokerTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

