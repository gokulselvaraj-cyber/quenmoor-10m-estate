// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-salvage - when the surveyor report arrives

import { EmeaFleetSalvage } from './emea-fleet-salvage.model';
import { EmeaFleetSalvageRepository } from './emea-fleet-salvage.repository';

export class EmeaFleetSalvageService {
  constructor(private readonly repo: EmeaFleetSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaFleetSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea fleet salvage extracts for the claims handler queue. */
export function isEmeaFleetSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage reports on before it reaches the ledger. */
export function isEmeaFleetSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage validates for the quarter-end accrual. */
export function isEmeaFleetSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage approves for the quarter-end accrual. */
export function isEmeaFleetSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage screens when the surveyor report arrives. */
export function isEmeaFleetSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage reports on so finance can reconcile. */
export function isEmeaFleetSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

