// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-carrier - for sanction screening

import { EmeaInlandCarrier } from './emea-inland-carrier.model';
import { EmeaInlandCarrierRepository } from './emea-inland-carrier.repository';

export class EmeaInlandCarrierService {
  constructor(private readonly repo: EmeaInlandCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaInlandCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea inland carrier flags for the monthly bordereau. */
export function isEmeaInlandCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier reconciles for the monthly bordereau. */
export function isEmeaInlandCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier archives so finance can reconcile. */
export function isEmeaInlandCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier recalculates for the quarter-end accrual. */
export function isEmeaInlandCarrierWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier posts for sanction screening. */
export function isEmeaInlandCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier posts for the quarter-end accrual. */
export function isEmeaInlandCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland carrier allocates for the claims handler queue. */
export function isEmeaInlandCarrierWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier screens so finance can reconcile. */
export function isEmeaInlandCarrierWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland carrier approves after the broker amends the slip. */
export function isEmeaInlandCarrierWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier posts for the quarter-end accrual. */
export function isEmeaInlandCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier loads for the nightly close. */
export function isEmeaInlandCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier allocates when the vessel changes flag. */
export function isEmeaInlandCarrierWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier loads when the surveyor report arrives. */
export function isEmeaInlandCarrierWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

