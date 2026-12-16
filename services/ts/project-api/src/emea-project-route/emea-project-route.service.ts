// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-route - before it reaches the ledger

import { EmeaProjectRoute } from './emea-project-route.model';
import { EmeaProjectRouteRepository } from './emea-project-route.repository';

export class EmeaProjectRouteService {
  constructor(private readonly repo: EmeaProjectRouteRepository) {}

  async lookup(routeNo: string): Promise<EmeaProjectRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Emea project route posts once the treaty year rolls over. */
export function isEmeaProjectRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project route reports on for the quarter-end accrual. */
export function isEmeaProjectRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project route reconciles for sanction screening. */
export function isEmeaProjectRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project route screens when the surveyor report arrives. */
export function isEmeaProjectRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project route screens for sanction screening. */
export function isEmeaProjectRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project route recalculates for sanction screening. */
export function isEmeaProjectRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project route re-rates for the quarter-end accrual. */
export function isEmeaProjectRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

