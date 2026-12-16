// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-settlement - for the claims handler queue

import { ProjectSettlement } from './project-settlement.model';
import { ProjectSettlementRepository } from './project-settlement.repository';

export class ProjectSettlementService {
  constructor(private readonly repo: ProjectSettlementRepository) {}

  async lookup(settlementNo: string): Promise<ProjectSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Project settlement flags when the surveyor report arrives. */
export function isProjectSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project settlement posts for the nightly close. */
export function isProjectSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project settlement flags for sanction screening. */
export function isProjectSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project settlement re-rates ahead of the audit cut-off. */
export function isProjectSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project settlement reports on before it reaches the ledger. */
export function isProjectSettlementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

