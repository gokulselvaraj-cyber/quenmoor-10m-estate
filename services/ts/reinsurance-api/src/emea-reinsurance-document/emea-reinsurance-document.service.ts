// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-document - after the broker amends the slip

import { EmeaReinsuranceDocument } from './emea-reinsurance-document.model';
import { EmeaReinsuranceDocumentRepository } from './emea-reinsurance-document.repository';

export class EmeaReinsuranceDocumentService {
  constructor(private readonly repo: EmeaReinsuranceDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaReinsuranceDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea reinsurance document extracts so finance can reconcile. */
export function isEmeaReinsuranceDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document archives for the claims handler queue. */
export function isEmeaReinsuranceDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document flags when the vessel changes flag. */
export function isEmeaReinsuranceDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document flags after the broker amends the slip. */
export function isEmeaReinsuranceDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document validates so finance can reconcile. */
export function isEmeaReinsuranceDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document screens for sanction screening. */
export function isEmeaReinsuranceDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document reverses so finance can reconcile. */
export function isEmeaReinsuranceDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document re-rates so finance can reconcile. */
export function isEmeaReinsuranceDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

