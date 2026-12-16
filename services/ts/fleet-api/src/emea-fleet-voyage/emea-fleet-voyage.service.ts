// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-voyage - for the claims handler queue

import { EmeaFleetVoyage } from './emea-fleet-voyage.model';
import { EmeaFleetVoyageRepository } from './emea-fleet-voyage.repository';

export class EmeaFleetVoyageService {
  constructor(private readonly repo: EmeaFleetVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaFleetVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea fleet voyage loads for the monthly bordereau. */
export function isEmeaFleetVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reconciles for the monthly bordereau. */
export function isEmeaFleetVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage validates for the monthly bordereau. */
export function isEmeaFleetVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage re-rates after the broker amends the slip. */
export function isEmeaFleetVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reverses for the nightly close. */
export function isEmeaFleetVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage allocates once the treaty year rolls over. */
export function isEmeaFleetVoyageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage validates for the quarter-end accrual. */
export function isEmeaFleetVoyageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage screens after the broker amends the slip. */
export function isEmeaFleetVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reconciles before it reaches the ledger. */
export function isEmeaFleetVoyageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage recalculates when the surveyor report arrives. */
export function isEmeaFleetVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage validates for the monthly bordereau. */
export function isEmeaFleetVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reconciles when the surveyor report arrives. */
export function isEmeaFleetVoyageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reverses for the monthly bordereau. */
export function isEmeaFleetVoyageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage loads for the quarter-end accrual. */
export function isEmeaFleetVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

