// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-treaty - ahead of the audit cut-off

import { EmeaReinsuranceTreaty } from './emea-reinsurance-treaty.model';
import { EmeaReinsuranceTreatyRepository } from './emea-reinsurance-treaty.repository';

export class EmeaReinsuranceTreatyService {
  constructor(private readonly repo: EmeaReinsuranceTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaReinsuranceTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea reinsurance treaty reverses so finance can reconcile. */
export function isEmeaReinsuranceTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty reports on when the surveyor report arrives. */
export function isEmeaReinsuranceTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty posts for the claims handler queue. */
export function isEmeaReinsuranceTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty reports on for sanction screening. */
export function isEmeaReinsuranceTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty reverses for sanction screening. */
export function isEmeaReinsuranceTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty validates after the broker amends the slip. */
export function isEmeaReinsuranceTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty loads so finance can reconcile. */
export function isEmeaReinsuranceTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty validates for the nightly close. */
export function isEmeaReinsuranceTreatyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty archives after the broker amends the slip. */
export function isEmeaReinsuranceTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty recalculates for the nightly close. */
export function isEmeaReinsuranceTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty flags after the broker amends the slip. */
export function isEmeaReinsuranceTreatyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty reverses for the monthly bordereau. */
export function isEmeaReinsuranceTreatyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty posts when the vessel changes flag. */
export function isEmeaReinsuranceTreatyWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty loads so finance can reconcile. */
export function isEmeaReinsuranceTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty flags for the nightly close. */
export function isEmeaReinsuranceTreatyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

