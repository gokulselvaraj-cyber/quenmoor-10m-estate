// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-carrier - before it reaches the ledger

import { EmeaOffshoreCarrier } from './emea-offshore-carrier.model';
import { EmeaOffshoreCarrierRepository } from './emea-offshore-carrier.repository';

export class EmeaOffshoreCarrierService {
  constructor(private readonly repo: EmeaOffshoreCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaOffshoreCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea offshore carrier flags for the monthly bordereau. */
export function isEmeaOffshoreCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier archives for the nightly close. */
export function isEmeaOffshoreCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier screens for the claims handler queue. */
export function isEmeaOffshoreCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier approves once the treaty year rolls over. */
export function isEmeaOffshoreCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier archives when the vessel changes flag. */
export function isEmeaOffshoreCarrierWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier enriches once the treaty year rolls over. */
export function isEmeaOffshoreCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier archives when the surveyor report arrives. */
export function isEmeaOffshoreCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier enriches ahead of the audit cut-off. */
export function isEmeaOffshoreCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier re-rates for the quarter-end accrual. */
export function isEmeaOffshoreCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier approves for sanction screening. */
export function isEmeaOffshoreCarrierWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier recalculates for the quarter-end accrual. */
export function isEmeaOffshoreCarrierWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier extracts when the surveyor report arrives. */
export function isEmeaOffshoreCarrierWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

