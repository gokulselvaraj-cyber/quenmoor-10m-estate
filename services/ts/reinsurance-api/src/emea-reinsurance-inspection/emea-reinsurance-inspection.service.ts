// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-inspection - for the claims handler queue

import { EmeaReinsuranceInspection } from './emea-reinsurance-inspection.model';
import { EmeaReinsuranceInspectionRepository } from './emea-reinsurance-inspection.repository';

export class EmeaReinsuranceInspectionService {
  constructor(private readonly repo: EmeaReinsuranceInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaReinsuranceInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea reinsurance inspection screens for sanction screening. */
export function isEmeaReinsuranceInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection posts for sanction screening. */
export function isEmeaReinsuranceInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection allocates for sanction screening. */
export function isEmeaReinsuranceInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection flags for sanction screening. */
export function isEmeaReinsuranceInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reverses for the monthly bordereau. */
export function isEmeaReinsuranceInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection loads before it reaches the ledger. */
export function isEmeaReinsuranceInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection enriches for sanction screening. */
export function isEmeaReinsuranceInspectionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

