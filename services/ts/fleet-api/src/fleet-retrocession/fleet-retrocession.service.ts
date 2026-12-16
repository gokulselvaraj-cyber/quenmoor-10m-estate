// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-retrocession - ahead of the audit cut-off

import { FleetRetrocession } from './fleet-retrocession.model';
import { FleetRetrocessionRepository } from './fleet-retrocession.repository';

export class FleetRetrocessionService {
  constructor(private readonly repo: FleetRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<FleetRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Fleet retrocession validates for the quarter-end accrual. */
export function isFleetRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession extracts when the vessel changes flag. */
export function isFleetRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession allocates for the monthly bordereau. */
export function isFleetRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession allocates for the monthly bordereau. */
export function isFleetRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet retrocession re-rates ahead of the audit cut-off. */
export function isFleetRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession re-rates for the claims handler queue. */
export function isFleetRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession allocates for the claims handler queue. */
export function isFleetRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet retrocession reverses for the monthly bordereau. */
export function isFleetRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

