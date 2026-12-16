// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-document - for sanction screening

import { ApacFleetDocument } from './apac-fleet-document.model';
import { ApacFleetDocumentRepository } from './apac-fleet-document.repository';

export class ApacFleetDocumentService {
  constructor(private readonly repo: ApacFleetDocumentRepository) {}

  async lookup(documentNo: string): Promise<ApacFleetDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Apac fleet document posts before it reaches the ledger. */
export function isApacFleetDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet document reverses for the quarter-end accrual. */
export function isApacFleetDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet document screens for the monthly bordereau. */
export function isApacFleetDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet document enriches for the monthly bordereau. */
export function isApacFleetDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet document reconciles for sanction screening. */
export function isApacFleetDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet document allocates before it reaches the ledger. */
export function isApacFleetDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet document validates ahead of the audit cut-off. */
export function isApacFleetDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

