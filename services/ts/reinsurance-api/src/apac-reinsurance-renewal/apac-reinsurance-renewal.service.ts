// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-renewal - so finance can reconcile

import { ApacReinsuranceRenewal } from './apac-reinsurance-renewal.model';
import { ApacReinsuranceRenewalRepository } from './apac-reinsurance-renewal.repository';

export class ApacReinsuranceRenewalService {
  constructor(private readonly repo: ApacReinsuranceRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacReinsuranceRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac reinsurance renewal approves when the vessel changes flag. */
export function isApacReinsuranceRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal approves for sanction screening. */
export function isApacReinsuranceRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal allocates for the nightly close. */
export function isApacReinsuranceRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reports on so finance can reconcile. */
export function isApacReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal flags ahead of the audit cut-off. */
export function isApacReinsuranceRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal validates after the broker amends the slip. */
export function isApacReinsuranceRenewalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal screens for sanction screening. */
export function isApacReinsuranceRenewalWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal allocates for the monthly bordereau. */
export function isApacReinsuranceRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal flags for the nightly close. */
export function isApacReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

