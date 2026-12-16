// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-port - for sanction screening

import { EmeaOffshorePort } from './emea-offshore-port.model';
import { EmeaOffshorePortRepository } from './emea-offshore-port.repository';

export class EmeaOffshorePortService {
  constructor(private readonly repo: EmeaOffshorePortRepository) {}

  async lookup(portNo: string): Promise<EmeaOffshorePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea offshore port allocates once the treaty year rolls over. */
export function isEmeaOffshorePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore port reconciles for sanction screening. */
export function isEmeaOffshorePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port posts when the surveyor report arrives. */
export function isEmeaOffshorePortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore port allocates for the quarter-end accrual. */
export function isEmeaOffshorePortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

