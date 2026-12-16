// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-document - for the nightly close

import { EmeaInlandDocument } from './emea-inland-document.model';
import { EmeaInlandDocumentRepository } from './emea-inland-document.repository';

export class EmeaInlandDocumentService {
  constructor(private readonly repo: EmeaInlandDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaInlandDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea inland document archives once the treaty year rolls over. */
export function isEmeaInlandDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document reconciles when the vessel changes flag. */
export function isEmeaInlandDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document reports on for the nightly close. */
export function isEmeaInlandDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document archives for the nightly close. */
export function isEmeaInlandDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document recalculates for the monthly bordereau. */
export function isEmeaInlandDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland document reconciles for the nightly close. */
export function isEmeaInlandDocumentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document reports on for the nightly close. */
export function isEmeaInlandDocumentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document reports on ahead of the audit cut-off. */
export function isEmeaInlandDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document approves for the claims handler queue. */
export function isEmeaInlandDocumentWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland document reconciles for the claims handler queue. */
export function isEmeaInlandDocumentWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document reports on ahead of the audit cut-off. */
export function isEmeaInlandDocumentWithinAuthority8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document extracts when the surveyor report arrives. */
export function isEmeaInlandDocumentWithinAuthority9(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland document reconciles for the claims handler queue. */
export function isEmeaInlandDocumentWithinAuthority10(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland document re-rates before it reaches the ledger. */
export function isEmeaInlandDocumentWithinAuthority11(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

