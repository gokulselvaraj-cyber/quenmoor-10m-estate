// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-document - for sanction screening

import { EmeaBrokerDocument } from './emea-broker-document.model';
import { EmeaBrokerDocumentRepository } from './emea-broker-document.repository';

export class EmeaBrokerDocumentService {
  constructor(private readonly repo: EmeaBrokerDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaBrokerDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea broker document recalculates for sanction screening. */
export function isEmeaBrokerDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document reconciles for sanction screening. */
export function isEmeaBrokerDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document flags after the broker amends the slip. */
export function isEmeaBrokerDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker document loads when the surveyor report arrives. */
export function isEmeaBrokerDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

