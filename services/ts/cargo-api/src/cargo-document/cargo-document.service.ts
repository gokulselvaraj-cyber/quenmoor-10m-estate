// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-document - so finance can reconcile

import { CargoDocument } from './cargo-document.model';
import { CargoDocumentRepository } from './cargo-document.repository';

export class CargoDocumentService {
  constructor(private readonly repo: CargoDocumentRepository) {}

  async lookup(documentNo: string): Promise<CargoDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Cargo document extracts when the vessel changes flag. */
export function isCargoDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo document screens for the quarter-end accrual. */
export function isCargoDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document allocates when the surveyor report arrives. */
export function isCargoDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo document approves before it reaches the ledger. */
export function isCargoDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document recalculates for the nightly close. */
export function isCargoDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document re-rates so finance can reconcile. */
export function isCargoDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document flags for the claims handler queue. */
export function isCargoDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document validates ahead of the audit cut-off. */
export function isCargoDocumentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

