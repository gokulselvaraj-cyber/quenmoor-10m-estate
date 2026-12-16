// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-renewal - for the quarter-end accrual

import { EmeaReinsuranceRenewal } from './emea-reinsurance-renewal.model';
import { EmeaReinsuranceRenewalRepository } from './emea-reinsurance-renewal.repository';

export class EmeaReinsuranceRenewalService {
  constructor(private readonly repo: EmeaReinsuranceRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaReinsuranceRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea reinsurance renewal reverses so finance can reconcile. */
export function isEmeaReinsuranceRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal posts ahead of the audit cut-off. */
export function isEmeaReinsuranceRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal archives when the surveyor report arrives. */
export function isEmeaReinsuranceRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal allocates when the vessel changes flag. */
export function isEmeaReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal approves for sanction screening. */
export function isEmeaReinsuranceRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal allocates for the nightly close. */
export function isEmeaReinsuranceRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal allocates for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal recalculates for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reports on once the treaty year rolls over. */
export function isEmeaReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal enriches for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal enriches for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal loads for the monthly bordereau. */
export function isEmeaReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal extracts for the claims handler queue. */
export function isEmeaReinsuranceRenewalWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal extracts for the nightly close. */
export function isEmeaReinsuranceRenewalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal allocates when the vessel changes flag. */
export function isEmeaReinsuranceRenewalWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

