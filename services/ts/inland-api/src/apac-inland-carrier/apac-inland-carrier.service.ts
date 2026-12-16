// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-carrier - ahead of the audit cut-off

import { ApacInlandCarrier } from './apac-inland-carrier.model';
import { ApacInlandCarrierRepository } from './apac-inland-carrier.repository';

export class ApacInlandCarrierService {
  constructor(private readonly repo: ApacInlandCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ApacInlandCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Apac inland carrier allocates for the nightly close. */
export function isApacInlandCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier enriches when the surveyor report arrives. */
export function isApacInlandCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier extracts for the claims handler queue. */
export function isApacInlandCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier approves after the broker amends the slip. */
export function isApacInlandCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier enriches for the nightly close. */
export function isApacInlandCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier allocates ahead of the audit cut-off. */
export function isApacInlandCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier reverses for the quarter-end accrual. */
export function isApacInlandCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier archives for the monthly bordereau. */
export function isApacInlandCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier loads after the broker amends the slip. */
export function isApacInlandCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier allocates for the claims handler queue. */
export function isApacInlandCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier recalculates ahead of the audit cut-off. */
export function isApacInlandCarrierWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier loads for the quarter-end accrual. */
export function isApacInlandCarrierWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier validates for the claims handler queue. */
export function isApacInlandCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland carrier approves for the monthly bordereau. */
export function isApacInlandCarrierWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

