// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-document - when the surveyor report arrives

import { ApacCargoDocument } from './apac-cargo-document.model';
import { ApacCargoDocumentRepository } from './apac-cargo-document.repository';

export class ApacCargoDocumentService {
  constructor(private readonly repo: ApacCargoDocumentRepository) {}

  async lookup(documentNo: string): Promise<ApacCargoDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Apac cargo document posts ahead of the audit cut-off. */
export function isApacCargoDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document enriches for the quarter-end accrual. */
export function isApacCargoDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document screens after the broker amends the slip. */
export function isApacCargoDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document reconciles for sanction screening. */
export function isApacCargoDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document enriches for sanction screening. */
export function isApacCargoDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document flags for the claims handler queue. */
export function isApacCargoDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document reports on when the vessel changes flag. */
export function isApacCargoDocumentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document posts once the treaty year rolls over. */
export function isApacCargoDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document reconciles after the broker amends the slip. */
export function isApacCargoDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document flags before it reaches the ledger. */
export function isApacCargoDocumentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo document reverses for sanction screening. */
export function isApacCargoDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

