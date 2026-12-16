// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-carrier - so finance can reconcile

import { ApacReinsuranceCarrier } from './apac-reinsurance-carrier.model';
import { ApacReinsuranceCarrierRepository } from './apac-reinsurance-carrier.repository';

export class ApacReinsuranceCarrierService {
  constructor(private readonly repo: ApacReinsuranceCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ApacReinsuranceCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Apac reinsurance carrier recalculates for the nightly close. */
export function isApacReinsuranceCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier posts when the surveyor report arrives. */
export function isApacReinsuranceCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier archives so finance can reconcile. */
export function isApacReinsuranceCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier approves for the nightly close. */
export function isApacReinsuranceCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier allocates so finance can reconcile. */
export function isApacReinsuranceCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier re-rates when the vessel changes flag. */
export function isApacReinsuranceCarrierWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier loads for the nightly close. */
export function isApacReinsuranceCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier loads after the broker amends the slip. */
export function isApacReinsuranceCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier validates before it reaches the ledger. */
export function isApacReinsuranceCarrierWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier screens so finance can reconcile. */
export function isApacReinsuranceCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier reverses when the vessel changes flag. */
export function isApacReinsuranceCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier reverses after the broker amends the slip. */
export function isApacReinsuranceCarrierWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier enriches ahead of the audit cut-off. */
export function isApacReinsuranceCarrierWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier allocates when the vessel changes flag. */
export function isApacReinsuranceCarrierWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

