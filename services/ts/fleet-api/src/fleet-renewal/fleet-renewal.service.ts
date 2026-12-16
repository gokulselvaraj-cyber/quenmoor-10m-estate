// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-renewal - for the claims handler queue

import { FleetRenewal } from './fleet-renewal.model';
import { FleetRenewalRepository } from './fleet-renewal.repository';

export class FleetRenewalService {
  constructor(private readonly repo: FleetRenewalRepository) {}

  async lookup(renewalNo: string): Promise<FleetRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Fleet renewal extracts for the monthly bordereau. */
export function isFleetRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal validates when the vessel changes flag. */
export function isFleetRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal reports on once the treaty year rolls over. */
export function isFleetRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal extracts after the broker amends the slip. */
export function isFleetRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal approves so finance can reconcile. */
export function isFleetRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet renewal approves for sanction screening. */
export function isFleetRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet renewal reverses once the treaty year rolls over. */
export function isFleetRenewalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal posts ahead of the audit cut-off. */
export function isFleetRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

