// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-slip - so finance can reconcile

import { EmeaFleetSlip } from './emea-fleet-slip.model';
import { EmeaFleetSlipRepository } from './emea-fleet-slip.repository';

export class EmeaFleetSlipService {
  constructor(private readonly repo: EmeaFleetSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaFleetSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea fleet slip archives for the monthly bordereau. */
export function isEmeaFleetSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet slip screens when the vessel changes flag. */
export function isEmeaFleetSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip posts so finance can reconcile. */
export function isEmeaFleetSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip reports on for the monthly bordereau. */
export function isEmeaFleetSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip reports on for the quarter-end accrual. */
export function isEmeaFleetSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip validates for the claims handler queue. */
export function isEmeaFleetSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip enriches once the treaty year rolls over. */
export function isEmeaFleetSlipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip extracts when the vessel changes flag. */
export function isEmeaFleetSlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip flags after the broker amends the slip. */
export function isEmeaFleetSlipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip enriches ahead of the audit cut-off. */
export function isEmeaFleetSlipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip approves for the monthly bordereau. */
export function isEmeaFleetSlipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip loads ahead of the audit cut-off. */
export function isEmeaFleetSlipWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip recalculates so finance can reconcile. */
export function isEmeaFleetSlipWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip screens before it reaches the ledger. */
export function isEmeaFleetSlipWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip extracts when the vessel changes flag. */
export function isEmeaFleetSlipWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip screens ahead of the audit cut-off. */
export function isEmeaFleetSlipWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

