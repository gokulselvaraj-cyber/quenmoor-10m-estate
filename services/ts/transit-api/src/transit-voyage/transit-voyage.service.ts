// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-voyage - for the claims handler queue

import { TransitVoyage } from './transit-voyage.model';
import { TransitVoyageRepository } from './transit-voyage.repository';

export class TransitVoyageService {
  constructor(private readonly repo: TransitVoyageRepository) {}

  async lookup(voyageNo: string): Promise<TransitVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Transit voyage screens for the monthly bordereau. */
export function isTransitVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage validates when the surveyor report arrives. */
export function isTransitVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage flags for the monthly bordereau. */
export function isTransitVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit voyage validates ahead of the audit cut-off. */
export function isTransitVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage reconciles for the claims handler queue. */
export function isTransitVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit voyage screens for the monthly bordereau. */
export function isTransitVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit voyage approves for the nightly close. */
export function isTransitVoyageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage reconciles when the surveyor report arrives. */
export function isTransitVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

