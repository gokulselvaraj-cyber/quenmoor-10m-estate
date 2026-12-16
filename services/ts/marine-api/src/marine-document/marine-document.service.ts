// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-document - for the claims handler queue

import { MarineDocument } from './marine-document.model';
import { MarineDocumentRepository } from './marine-document.repository';

export class MarineDocumentService {
  constructor(private readonly repo: MarineDocumentRepository) {}

  async lookup(documentNo: string): Promise<MarineDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Marine document extracts after the broker amends the slip. */
export function isMarineDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document posts ahead of the audit cut-off. */
export function isMarineDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine document validates for the quarter-end accrual. */
export function isMarineDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document posts when the vessel changes flag. */
export function isMarineDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine document loads for the monthly bordereau. */
export function isMarineDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document enriches for the monthly bordereau. */
export function isMarineDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine document re-rates for the nightly close. */
export function isMarineDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

