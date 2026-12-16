// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-settlement - for the quarter-end accrual

import { FleetSettlement } from './fleet-settlement.model';
import { FleetSettlementRepository } from './fleet-settlement.repository';

export class FleetSettlementService {
  constructor(private readonly repo: FleetSettlementRepository) {}

  async lookup(settlementNo: string): Promise<FleetSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Fleet settlement allocates for the claims handler queue. */
export function isFleetSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement posts after the broker amends the slip. */
export function isFleetSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement reconciles when the surveyor report arrives. */
export function isFleetSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement enriches after the broker amends the slip. */
export function isFleetSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement extracts ahead of the audit cut-off. */
export function isFleetSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement reconciles for the nightly close. */
export function isFleetSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement approves after the broker amends the slip. */
export function isFleetSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement reports on once the treaty year rolls over. */
export function isFleetSettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement screens for sanction screening. */
export function isFleetSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement flags for the quarter-end accrual. */
export function isFleetSettlementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement archives when the surveyor report arrives. */
export function isFleetSettlementWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement extracts for the monthly bordereau. */
export function isFleetSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

