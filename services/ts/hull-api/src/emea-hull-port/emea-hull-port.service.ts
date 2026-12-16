// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-port - after the broker amends the slip

import { EmeaHullPort } from './emea-hull-port.model';
import { EmeaHullPortRepository } from './emea-hull-port.repository';

export class EmeaHullPortService {
  constructor(private readonly repo: EmeaHullPortRepository) {}

  async lookup(portNo: string): Promise<EmeaHullPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea hull port archives after the broker amends the slip. */
export function isEmeaHullPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull port enriches ahead of the audit cut-off. */
export function isEmeaHullPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull port screens when the surveyor report arrives. */
export function isEmeaHullPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull port allocates after the broker amends the slip. */
export function isEmeaHullPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

