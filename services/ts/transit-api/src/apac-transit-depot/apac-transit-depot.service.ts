// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-depot - for the claims handler queue

import { ApacTransitDepot } from './apac-transit-depot.model';
import { ApacTransitDepotRepository } from './apac-transit-depot.repository';

export class ApacTransitDepotService {
  constructor(private readonly repo: ApacTransitDepotRepository) {}

  async lookup(depotNo: string): Promise<ApacTransitDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Apac transit depot re-rates for the claims handler queue. */
export function isApacTransitDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit depot extracts after the broker amends the slip. */
export function isApacTransitDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot loads when the surveyor report arrives. */
export function isApacTransitDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot reverses so finance can reconcile. */
export function isApacTransitDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot screens so finance can reconcile. */
export function isApacTransitDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit depot enriches for the monthly bordereau. */
export function isApacTransitDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot reverses for sanction screening. */
export function isApacTransitDepotWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot re-rates after the broker amends the slip. */
export function isApacTransitDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

