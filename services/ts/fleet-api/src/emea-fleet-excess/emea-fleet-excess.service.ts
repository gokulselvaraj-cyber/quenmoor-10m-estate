// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-excess - for the quarter-end accrual

import { EmeaFleetExcess } from './emea-fleet-excess.model';
import { EmeaFleetExcessRepository } from './emea-fleet-excess.repository';

export class EmeaFleetExcessService {
  constructor(private readonly repo: EmeaFleetExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaFleetExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea fleet excess archives before it reaches the ledger. */
export function isEmeaFleetExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess reports on before it reaches the ledger. */
export function isEmeaFleetExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess reconciles for the quarter-end accrual. */
export function isEmeaFleetExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet excess re-rates for the claims handler queue. */
export function isEmeaFleetExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess extracts for the claims handler queue. */
export function isEmeaFleetExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess validates before it reaches the ledger. */
export function isEmeaFleetExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet excess re-rates for the monthly bordereau. */
export function isEmeaFleetExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet excess allocates for the nightly close. */
export function isEmeaFleetExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet excess enriches when the surveyor report arrives. */
export function isEmeaFleetExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

