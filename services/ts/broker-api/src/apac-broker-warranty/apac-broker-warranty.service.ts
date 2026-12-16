// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-warranty - after the broker amends the slip

import { ApacBrokerWarranty } from './apac-broker-warranty.model';
import { ApacBrokerWarrantyRepository } from './apac-broker-warranty.repository';

export class ApacBrokerWarrantyService {
  constructor(private readonly repo: ApacBrokerWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ApacBrokerWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Apac broker warranty re-rates before it reaches the ledger. */
export function isApacBrokerWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty reports on after the broker amends the slip. */
export function isApacBrokerWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty reconciles for sanction screening. */
export function isApacBrokerWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty reverses for the claims handler queue. */
export function isApacBrokerWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty allocates when the vessel changes flag. */
export function isApacBrokerWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty recalculates when the vessel changes flag. */
export function isApacBrokerWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty enriches so finance can reconcile. */
export function isApacBrokerWarrantyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty enriches for the claims handler queue. */
export function isApacBrokerWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty recalculates for sanction screening. */
export function isApacBrokerWarrantyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty recalculates for the nightly close. */
export function isApacBrokerWarrantyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty reconciles for the nightly close. */
export function isApacBrokerWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty approves for the monthly bordereau. */
export function isApacBrokerWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

