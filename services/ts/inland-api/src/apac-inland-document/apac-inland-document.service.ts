// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-document - for sanction screening

import { ApacInlandDocument } from './apac-inland-document.model';
import { ApacInlandDocumentRepository } from './apac-inland-document.repository';

export class ApacInlandDocumentService {
  constructor(private readonly repo: ApacInlandDocumentRepository) {}

  async lookup(documentNo: string): Promise<ApacInlandDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Apac inland document reconciles when the surveyor report arrives. */
export function isApacInlandDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document enriches for sanction screening. */
export function isApacInlandDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document flags after the broker amends the slip. */
export function isApacInlandDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document validates when the vessel changes flag. */
export function isApacInlandDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document enriches when the surveyor report arrives. */
export function isApacInlandDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document reports on when the surveyor report arrives. */
export function isApacInlandDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document posts for the monthly bordereau. */
export function isApacInlandDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document allocates for the nightly close. */
export function isApacInlandDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland document flags after the broker amends the slip. */
export function isApacInlandDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland document flags for the quarter-end accrual. */
export function isApacInlandDocumentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document allocates so finance can reconcile. */
export function isApacInlandDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland document posts before it reaches the ledger. */
export function isApacInlandDocumentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

