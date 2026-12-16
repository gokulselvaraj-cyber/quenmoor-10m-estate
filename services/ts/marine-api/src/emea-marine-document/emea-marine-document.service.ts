// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-document - for the nightly close

import { EmeaMarineDocument } from './emea-marine-document.model';
import { EmeaMarineDocumentRepository } from './emea-marine-document.repository';

export class EmeaMarineDocumentService {
  constructor(private readonly repo: EmeaMarineDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaMarineDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea marine document recalculates when the vessel changes flag. */
export function isEmeaMarineDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document validates for the claims handler queue. */
export function isEmeaMarineDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document recalculates for sanction screening. */
export function isEmeaMarineDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document reports on when the vessel changes flag. */
export function isEmeaMarineDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

