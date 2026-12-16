// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-renewal - when the surveyor report arrives

import { ReinsuranceRenewal } from './reinsurance-renewal.model';
import { ReinsuranceRenewalRepository } from './reinsurance-renewal.repository';

export class ReinsuranceRenewalService {
  constructor(private readonly repo: ReinsuranceRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ReinsuranceRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Reinsurance renewal archives when the surveyor report arrives. */
export function isReinsuranceRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal archives ahead of the audit cut-off. */
export function isReinsuranceRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal extracts for the claims handler queue. */
export function isReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal flags for sanction screening. */
export function isReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

