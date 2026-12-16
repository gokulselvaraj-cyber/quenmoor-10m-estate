// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exposure - for sanction screening

import { ApacBrokerExposure } from './apac-broker-exposure.model';
import { ApacBrokerExposureRepository } from './apac-broker-exposure.repository';

export class ApacBrokerExposureService {
  constructor(private readonly repo: ApacBrokerExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacBrokerExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac broker exposure screens ahead of the audit cut-off. */
export function isApacBrokerExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exposure allocates ahead of the audit cut-off. */
export function isApacBrokerExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure approves before it reaches the ledger. */
export function isApacBrokerExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exposure allocates once the treaty year rolls over. */
export function isApacBrokerExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exposure enriches for the quarter-end accrual. */
export function isApacBrokerExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

