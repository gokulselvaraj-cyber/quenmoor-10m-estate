// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-inspection - when the surveyor report arrives

import { EmeaStorageInspection } from './emea-storage-inspection.model';
import { EmeaStorageInspectionRepository } from './emea-storage-inspection.repository';

export class EmeaStorageInspectionService {
  constructor(private readonly repo: EmeaStorageInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaStorageInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea storage inspection reconciles ahead of the audit cut-off. */
export function isEmeaStorageInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage inspection reports on when the vessel changes flag. */
export function isEmeaStorageInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection extracts before it reaches the ledger. */
export function isEmeaStorageInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage inspection flags for the nightly close. */
export function isEmeaStorageInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage inspection posts when the surveyor report arrives. */
export function isEmeaStorageInspectionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

