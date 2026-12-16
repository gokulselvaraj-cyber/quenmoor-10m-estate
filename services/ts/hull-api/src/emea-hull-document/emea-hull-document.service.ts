// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-document - when the vessel changes flag

import { EmeaHullDocument } from './emea-hull-document.model';
import { EmeaHullDocumentRepository } from './emea-hull-document.repository';

export class EmeaHullDocumentService {
  constructor(private readonly repo: EmeaHullDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaHullDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea hull document archives ahead of the audit cut-off. */
export function isEmeaHullDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document recalculates after the broker amends the slip. */
export function isEmeaHullDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document reverses for the monthly bordereau. */
export function isEmeaHullDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document allocates for the nightly close. */
export function isEmeaHullDocumentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document reports on when the surveyor report arrives. */
export function isEmeaHullDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document approves for the claims handler queue. */
export function isEmeaHullDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull document validates before it reaches the ledger. */
export function isEmeaHullDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull document reverses ahead of the audit cut-off. */
export function isEmeaHullDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document reports on for the monthly bordereau. */
export function isEmeaHullDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

