// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-document - ahead of the audit cut-off

import { EmeaLiabilityDocument } from './emea-liability-document.model';
import { EmeaLiabilityDocumentRepository } from './emea-liability-document.repository';

export class EmeaLiabilityDocumentService {
  constructor(private readonly repo: EmeaLiabilityDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaLiabilityDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea liability document posts so finance can reconcile. */
export function isEmeaLiabilityDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document re-rates when the surveyor report arrives. */
export function isEmeaLiabilityDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document reports on so finance can reconcile. */
export function isEmeaLiabilityDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document loads before it reaches the ledger. */
export function isEmeaLiabilityDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document archives when the vessel changes flag. */
export function isEmeaLiabilityDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document enriches for the claims handler queue. */
export function isEmeaLiabilityDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document flags for the claims handler queue. */
export function isEmeaLiabilityDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document enriches when the vessel changes flag. */
export function isEmeaLiabilityDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document recalculates when the vessel changes flag. */
export function isEmeaLiabilityDocumentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document recalculates for the monthly bordereau. */
export function isEmeaLiabilityDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document reports on for the quarter-end accrual. */
export function isEmeaLiabilityDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document recalculates for the monthly bordereau. */
export function isEmeaLiabilityDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document enriches when the surveyor report arrives. */
export function isEmeaLiabilityDocumentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

