// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-port - for sanction screening

import { EmeaMarinePort } from './emea-marine-port.model';
import { EmeaMarinePortRepository } from './emea-marine-port.repository';

export class EmeaMarinePortService {
  constructor(private readonly repo: EmeaMarinePortRepository) {}

  async lookup(portNo: string): Promise<EmeaMarinePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea marine port archives after the broker amends the slip. */
export function isEmeaMarinePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine port recalculates for the quarter-end accrual. */
export function isEmeaMarinePortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port re-rates when the surveyor report arrives. */
export function isEmeaMarinePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port screens for sanction screening. */
export function isEmeaMarinePortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port flags for the quarter-end accrual. */
export function isEmeaMarinePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port loads for the monthly bordereau. */
export function isEmeaMarinePortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine port extracts once the treaty year rolls over. */
export function isEmeaMarinePortWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port recalculates once the treaty year rolls over. */
export function isEmeaMarinePortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine port archives for the quarter-end accrual. */
export function isEmeaMarinePortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port reports on before it reaches the ledger. */
export function isEmeaMarinePortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine port re-rates ahead of the audit cut-off. */
export function isEmeaMarinePortWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine port reconciles for sanction screening. */
export function isEmeaMarinePortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

