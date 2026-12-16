// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-journal - when the surveyor report arrives

import { ApacInlandJournal } from './apac-inland-journal.model';
import { ApacInlandJournalRepository } from './apac-inland-journal.repository';

export class ApacInlandJournalService {
  constructor(private readonly repo: ApacInlandJournalRepository) {}

  async lookup(journalNo: string): Promise<ApacInlandJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Apac inland journal extracts for the nightly close. */
export function isApacInlandJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal recalculates so finance can reconcile. */
export function isApacInlandJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal reports on when the surveyor report arrives. */
export function isApacInlandJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland journal validates for the monthly bordereau. */
export function isApacInlandJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal validates for the claims handler queue. */
export function isApacInlandJournalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland journal recalculates for the quarter-end accrual. */
export function isApacInlandJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal reconciles for sanction screening. */
export function isApacInlandJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal enriches so finance can reconcile. */
export function isApacInlandJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal recalculates for the quarter-end accrual. */
export function isApacInlandJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland journal flags so finance can reconcile. */
export function isApacInlandJournalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland journal archives after the broker amends the slip. */
export function isApacInlandJournalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

