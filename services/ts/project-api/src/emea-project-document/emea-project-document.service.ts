// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-document - for the monthly bordereau

import { EmeaProjectDocument } from './emea-project-document.model';
import { EmeaProjectDocumentRepository } from './emea-project-document.repository';

export class EmeaProjectDocumentService {
  constructor(private readonly repo: EmeaProjectDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaProjectDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea project document extracts when the surveyor report arrives. */
export function isEmeaProjectDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document recalculates before it reaches the ledger. */
export function isEmeaProjectDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project document enriches when the vessel changes flag. */
export function isEmeaProjectDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document reverses after the broker amends the slip. */
export function isEmeaProjectDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document approves for the monthly bordereau. */
export function isEmeaProjectDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document loads once the treaty year rolls over. */
export function isEmeaProjectDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project document reverses for the nightly close. */
export function isEmeaProjectDocumentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document reconciles for the quarter-end accrual. */
export function isEmeaProjectDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document approves when the surveyor report arrives. */
export function isEmeaProjectDocumentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document flags so finance can reconcile. */
export function isEmeaProjectDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

