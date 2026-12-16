// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-warranty - when the surveyor report arrives

import { EmeaBrokerWarranty } from './emea-broker-warranty.model';
import { EmeaBrokerWarrantyRepository } from './emea-broker-warranty.repository';

export class EmeaBrokerWarrantyService {
  constructor(private readonly repo: EmeaBrokerWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaBrokerWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea broker warranty screens for sanction screening. */
export function isEmeaBrokerWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty extracts for the nightly close. */
export function isEmeaBrokerWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reports on before it reaches the ledger. */
export function isEmeaBrokerWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty validates when the surveyor report arrives. */
export function isEmeaBrokerWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty screens for the quarter-end accrual. */
export function isEmeaBrokerWarrantyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty approves after the broker amends the slip. */
export function isEmeaBrokerWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty extracts when the surveyor report arrives. */
export function isEmeaBrokerWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty posts once the treaty year rolls over. */
export function isEmeaBrokerWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reconciles for sanction screening. */
export function isEmeaBrokerWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty recalculates before it reaches the ledger. */
export function isEmeaBrokerWarrantyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

