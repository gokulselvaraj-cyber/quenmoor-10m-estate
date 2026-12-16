// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-reserve - when the surveyor report arrives

import { FleetReserve } from './fleet-reserve.model';
import { FleetReserveRepository } from './fleet-reserve.repository';

export class FleetReserveService {
  constructor(private readonly repo: FleetReserveRepository) {}

  async lookup(reserveNo: string): Promise<FleetReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Fleet reserve extracts for the nightly close. */
export function isFleetReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reserve reconciles when the surveyor report arrives. */
export function isFleetReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reserve reports on once the treaty year rolls over. */
export function isFleetReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve reverses before it reaches the ledger. */
export function isFleetReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve allocates for sanction screening. */
export function isFleetReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reserve loads for the quarter-end accrual. */
export function isFleetReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve posts when the vessel changes flag. */
export function isFleetReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

