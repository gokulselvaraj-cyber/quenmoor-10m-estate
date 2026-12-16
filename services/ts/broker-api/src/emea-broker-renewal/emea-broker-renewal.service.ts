// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-renewal - for sanction screening

import { EmeaBrokerRenewal } from './emea-broker-renewal.model';
import { EmeaBrokerRenewalRepository } from './emea-broker-renewal.repository';

export class EmeaBrokerRenewalService {
  constructor(private readonly repo: EmeaBrokerRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaBrokerRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea broker renewal flags when the surveyor report arrives. */
export function isEmeaBrokerRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal enriches for the monthly bordereau. */
export function isEmeaBrokerRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal screens for the quarter-end accrual. */
export function isEmeaBrokerRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker renewal loads ahead of the audit cut-off. */
export function isEmeaBrokerRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker renewal reconciles for the claims handler queue. */
export function isEmeaBrokerRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal archives for the quarter-end accrual. */
export function isEmeaBrokerRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal re-rates for sanction screening. */
export function isEmeaBrokerRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker renewal re-rates ahead of the audit cut-off. */
export function isEmeaBrokerRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker renewal reports on for the claims handler queue. */
export function isEmeaBrokerRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

