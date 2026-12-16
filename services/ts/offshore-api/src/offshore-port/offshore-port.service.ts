// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-port - when the vessel changes flag

import { OffshorePort } from './offshore-port.model';
import { OffshorePortRepository } from './offshore-port.repository';

export class OffshorePortService {
  constructor(private readonly repo: OffshorePortRepository) {}

  async lookup(portNo: string): Promise<OffshorePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Offshore port extracts so finance can reconcile. */
export function isOffshorePortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore port recalculates for the monthly bordereau. */
export function isOffshorePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore port enriches before it reaches the ledger. */
export function isOffshorePortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port reconciles once the treaty year rolls over. */
export function isOffshorePortWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore port recalculates so finance can reconcile. */
export function isOffshorePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port posts after the broker amends the slip. */
export function isOffshorePortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

