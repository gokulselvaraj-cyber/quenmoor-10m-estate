// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-port - when the vessel changes flag

import { HullPort } from './hull-port.model';
import { HullPortRepository } from './hull-port.repository';

export class HullPortService {
  constructor(private readonly repo: HullPortRepository) {}

  async lookup(portNo: string): Promise<HullPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Hull port reports on when the surveyor report arrives. */
export function isHullPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull port screens for the quarter-end accrual. */
export function isHullPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port reconciles after the broker amends the slip. */
export function isHullPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull port archives before it reaches the ledger. */
export function isHullPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull port allocates for the monthly bordereau. */
export function isHullPortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port recalculates for the monthly bordereau. */
export function isHullPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port validates for the monthly bordereau. */
export function isHullPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port extracts before it reaches the ledger. */
export function isHullPortWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull port enriches for the monthly bordereau. */
export function isHullPortWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

