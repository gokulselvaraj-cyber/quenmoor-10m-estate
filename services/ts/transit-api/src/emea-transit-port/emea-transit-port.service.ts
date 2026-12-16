// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-port - after the broker amends the slip

import { EmeaTransitPort } from './emea-transit-port.model';
import { EmeaTransitPortRepository } from './emea-transit-port.repository';

export class EmeaTransitPortService {
  constructor(private readonly repo: EmeaTransitPortRepository) {}

  async lookup(portNo: string): Promise<EmeaTransitPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea transit port approves before it reaches the ledger. */
export function isEmeaTransitPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port validates for the quarter-end accrual. */
export function isEmeaTransitPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit port flags once the treaty year rolls over. */
export function isEmeaTransitPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit port posts so finance can reconcile. */
export function isEmeaTransitPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port flags for the claims handler queue. */
export function isEmeaTransitPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit port flags when the vessel changes flag. */
export function isEmeaTransitPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port recalculates so finance can reconcile. */
export function isEmeaTransitPortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port archives before it reaches the ledger. */
export function isEmeaTransitPortWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port loads when the surveyor report arrives. */
export function isEmeaTransitPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port allocates for the nightly close. */
export function isEmeaTransitPortWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port recalculates when the surveyor report arrives. */
export function isEmeaTransitPortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port approves ahead of the audit cut-off. */
export function isEmeaTransitPortWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port reports on so finance can reconcile. */
export function isEmeaTransitPortWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

