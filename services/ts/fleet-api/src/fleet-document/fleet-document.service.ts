// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-document - for the claims handler queue

import { FleetDocument } from './fleet-document.model';
import { FleetDocumentRepository } from './fleet-document.repository';

export class FleetDocumentService {
  constructor(private readonly repo: FleetDocumentRepository) {}

  async lookup(documentNo: string): Promise<FleetDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Fleet document re-rates after the broker amends the slip. */
export function isFleetDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet document screens after the broker amends the slip. */
export function isFleetDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet document archives ahead of the audit cut-off. */
export function isFleetDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet document reconciles before it reaches the ledger. */
export function isFleetDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet document recalculates for the monthly bordereau. */
export function isFleetDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

