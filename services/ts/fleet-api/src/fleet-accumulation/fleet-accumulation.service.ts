// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-accumulation - for the claims handler queue

import { FleetAccumulation } from './fleet-accumulation.model';
import { FleetAccumulationRepository } from './fleet-accumulation.repository';

export class FleetAccumulationService {
  constructor(private readonly repo: FleetAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<FleetAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Fleet accumulation reverses ahead of the audit cut-off. */
export function isFleetAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet accumulation loads when the vessel changes flag. */
export function isFleetAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet accumulation reconciles for sanction screening. */
export function isFleetAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet accumulation reverses before it reaches the ledger. */
export function isFleetAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

