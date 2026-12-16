// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exposure - for sanction screening

import { EmeaBrokerExposure } from './emea-broker-exposure.model';
import { EmeaBrokerExposureRepository } from './emea-broker-exposure.repository';

export class EmeaBrokerExposureService {
  constructor(private readonly repo: EmeaBrokerExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaBrokerExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea broker exposure allocates when the surveyor report arrives. */
export function isEmeaBrokerExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure validates before it reaches the ledger. */
export function isEmeaBrokerExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exposure enriches for the monthly bordereau. */
export function isEmeaBrokerExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure approves before it reaches the ledger. */
export function isEmeaBrokerExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure validates when the surveyor report arrives. */
export function isEmeaBrokerExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure reverses for sanction screening. */
export function isEmeaBrokerExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exposure recalculates for the quarter-end accrual. */
export function isEmeaBrokerExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

