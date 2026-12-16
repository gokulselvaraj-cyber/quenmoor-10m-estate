// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-document - when the surveyor report arrives

import { ApacTransitDocument } from './apac-transit-document.model';
import { ApacTransitDocumentRepository } from './apac-transit-document.repository';

export class ApacTransitDocumentService {
  constructor(private readonly repo: ApacTransitDocumentRepository) {}

  async lookup(documentNo: string): Promise<ApacTransitDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Apac transit document archives before it reaches the ledger. */
export function isApacTransitDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit document recalculates after the broker amends the slip. */
export function isApacTransitDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document reconciles ahead of the audit cut-off. */
export function isApacTransitDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit document approves once the treaty year rolls over. */
export function isApacTransitDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document flags so finance can reconcile. */
export function isApacTransitDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit document reverses for sanction screening. */
export function isApacTransitDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document flags for the claims handler queue. */
export function isApacTransitDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit document posts once the treaty year rolls over. */
export function isApacTransitDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document re-rates when the surveyor report arrives. */
export function isApacTransitDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit document validates so finance can reconcile. */
export function isApacTransitDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

