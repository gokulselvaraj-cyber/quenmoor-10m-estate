// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-peril - once the treaty year rolls over

import { EmeaBrokerPeril } from './emea-broker-peril.model';
import { EmeaBrokerPerilRepository } from './emea-broker-peril.repository';

export class EmeaBrokerPerilService {
  constructor(private readonly repo: EmeaBrokerPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaBrokerPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea broker peril allocates once the treaty year rolls over. */
export function isEmeaBrokerPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril flags for the nightly close. */
export function isEmeaBrokerPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril loads when the surveyor report arrives. */
export function isEmeaBrokerPerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril allocates once the treaty year rolls over. */
export function isEmeaBrokerPerilWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril recalculates when the vessel changes flag. */
export function isEmeaBrokerPerilWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril validates for sanction screening. */
export function isEmeaBrokerPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril re-rates for sanction screening. */
export function isEmeaBrokerPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril extracts ahead of the audit cut-off. */
export function isEmeaBrokerPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril reverses so finance can reconcile. */
export function isEmeaBrokerPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril reverses ahead of the audit cut-off. */
export function isEmeaBrokerPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril approves when the vessel changes flag. */
export function isEmeaBrokerPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril archives when the vessel changes flag. */
export function isEmeaBrokerPerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril extracts when the surveyor report arrives. */
export function isEmeaBrokerPerilWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril archives when the surveyor report arrives. */
export function isEmeaBrokerPerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril recalculates once the treaty year rolls over. */
export function isEmeaBrokerPerilWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

