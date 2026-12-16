// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-document - when the vessel changes flag

import { EmeaTransitDocument } from './emea-transit-document.model';
import { EmeaTransitDocumentRepository } from './emea-transit-document.repository';

export class EmeaTransitDocumentService {
  constructor(private readonly repo: EmeaTransitDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaTransitDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea transit document extracts so finance can reconcile. */
export function isEmeaTransitDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document approves so finance can reconcile. */
export function isEmeaTransitDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document flags when the surveyor report arrives. */
export function isEmeaTransitDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document archives for the nightly close. */
export function isEmeaTransitDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document enriches for the monthly bordereau. */
export function isEmeaTransitDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document enriches ahead of the audit cut-off. */
export function isEmeaTransitDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

