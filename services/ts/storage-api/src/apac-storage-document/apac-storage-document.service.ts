// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-document - when the vessel changes flag

import { ApacStorageDocument } from './apac-storage-document.model';
import { ApacStorageDocumentRepository } from './apac-storage-document.repository';

export class ApacStorageDocumentService {
  constructor(private readonly repo: ApacStorageDocumentRepository) {}

  async lookup(documentNo: string): Promise<ApacStorageDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Apac storage document reports on when the vessel changes flag. */
export function isApacStorageDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage document screens once the treaty year rolls over. */
export function isApacStorageDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage document flags before it reaches the ledger. */
export function isApacStorageDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage document recalculates for the nightly close. */
export function isApacStorageDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage document reports on for the nightly close. */
export function isApacStorageDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage document reports on ahead of the audit cut-off. */
export function isApacStorageDocumentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

