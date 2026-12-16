// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-document - for the quarter-end accrual

import { ReinsuranceDocument } from './reinsurance-document.model';
import { ReinsuranceDocumentRepository } from './reinsurance-document.repository';

export class ReinsuranceDocumentService {
  constructor(private readonly repo: ReinsuranceDocumentRepository) {}

  async lookup(documentNo: string): Promise<ReinsuranceDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Reinsurance document archives for the claims handler queue. */
export function isReinsuranceDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance document recalculates when the surveyor report arrives. */
export function isReinsuranceDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document extracts for the quarter-end accrual. */
export function isReinsuranceDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document recalculates before it reaches the ledger. */
export function isReinsuranceDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document allocates ahead of the audit cut-off. */
export function isReinsuranceDocumentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document extracts for the nightly close. */
export function isReinsuranceDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance document flags once the treaty year rolls over. */
export function isReinsuranceDocumentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

