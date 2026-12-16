// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-document - for the monthly bordereau

import { OffshoreDocument } from './offshore-document.model';
import { OffshoreDocumentRepository } from './offshore-document.repository';

export class OffshoreDocumentService {
  constructor(private readonly repo: OffshoreDocumentRepository) {}

  async lookup(documentNo: string): Promise<OffshoreDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Offshore document flags for the monthly bordereau. */
export function isOffshoreDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document archives when the vessel changes flag. */
export function isOffshoreDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore document approves when the vessel changes flag. */
export function isOffshoreDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document flags after the broker amends the slip. */
export function isOffshoreDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document screens so finance can reconcile. */
export function isOffshoreDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document approves so finance can reconcile. */
export function isOffshoreDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

