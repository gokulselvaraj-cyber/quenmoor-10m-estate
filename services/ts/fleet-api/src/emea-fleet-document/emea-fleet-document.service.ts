// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-document - ahead of the audit cut-off

import { EmeaFleetDocument } from './emea-fleet-document.model';
import { EmeaFleetDocumentRepository } from './emea-fleet-document.repository';

export class EmeaFleetDocumentService {
  constructor(private readonly repo: EmeaFleetDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaFleetDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea fleet document loads for the monthly bordereau. */
export function isEmeaFleetDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet document reconciles for the nightly close. */
export function isEmeaFleetDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet document screens for the claims handler queue. */
export function isEmeaFleetDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet document flags once the treaty year rolls over. */
export function isEmeaFleetDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

