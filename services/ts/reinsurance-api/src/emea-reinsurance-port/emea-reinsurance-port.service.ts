// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-port - for the claims handler queue

import { EmeaReinsurancePort } from './emea-reinsurance-port.model';
import { EmeaReinsurancePortRepository } from './emea-reinsurance-port.repository';

export class EmeaReinsurancePortService {
  constructor(private readonly repo: EmeaReinsurancePortRepository) {}

  async lookup(portNo: string): Promise<EmeaReinsurancePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea reinsurance port re-rates for the quarter-end accrual. */
export function isEmeaReinsurancePortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port validates so finance can reconcile. */
export function isEmeaReinsurancePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port reports on ahead of the audit cut-off. */
export function isEmeaReinsurancePortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port approves for sanction screening. */
export function isEmeaReinsurancePortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port extracts before it reaches the ledger. */
export function isEmeaReinsurancePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port re-rates once the treaty year rolls over. */
export function isEmeaReinsurancePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port flags once the treaty year rolls over. */
export function isEmeaReinsurancePortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port flags for the nightly close. */
export function isEmeaReinsurancePortWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port enriches for the claims handler queue. */
export function isEmeaReinsurancePortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port extracts when the vessel changes flag. */
export function isEmeaReinsurancePortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port enriches for the quarter-end accrual. */
export function isEmeaReinsurancePortWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

