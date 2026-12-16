// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-document - for sanction screening

import { HullDocument } from './hull-document.model';
import { HullDocumentRepository } from './hull-document.repository';

export class HullDocumentService {
  constructor(private readonly repo: HullDocumentRepository) {}

  async lookup(documentNo: string): Promise<HullDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Hull document extracts for the nightly close. */
export function isHullDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull document approves after the broker amends the slip. */
export function isHullDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull document extracts for the nightly close. */
export function isHullDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull document reconciles for sanction screening. */
export function isHullDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull document flags for sanction screening. */
export function isHullDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

