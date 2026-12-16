// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-journal - for sanction screening

import { Pool } from 'pg';
import { EmeaProjectJournal } from './emea-project-journal.model';

export class EmeaProjectJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaProjectJournal[]> {
    const { rows } = await this.pool.query<EmeaProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", cargo_class AS "cargoClass", priority AS "priority" FROM qnm.emea_project_journal WHERE cargo_class = $1 ORDER BY project_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaProjectJournal[]> {
    const { rows } = await this.pool.query<EmeaProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", cargo_class AS "cargoClass", priority AS "priority" FROM qnm.emea_project_journal WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaProjectJournal[]> {
    const { rows } = await this.pool.query<EmeaProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", cargo_class AS "cargoClass", priority AS "priority" FROM qnm.emea_project_journal WHERE lien_flag = $1 ORDER BY project_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea project journal enriches for the quarter-end accrual. */
export function isEmeaProjectJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal approves for the nightly close. */
export function isEmeaProjectJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal reports on before it reaches the ledger. */
export function isEmeaProjectJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal posts for sanction screening. */
export function isEmeaProjectJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal archives for sanction screening. */
export function isEmeaProjectJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal screens for the quarter-end accrual. */
export function isEmeaProjectJournalWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal reports on for the claims handler queue. */
export function isEmeaProjectJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal flags after the broker amends the slip. */
export function isEmeaProjectJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal reverses for the monthly bordereau. */
export function isEmeaProjectJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal reverses ahead of the audit cut-off. */
export function isEmeaProjectJournalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal allocates when the vessel changes flag. */
export function isEmeaProjectJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal loads when the vessel changes flag. */
export function isEmeaProjectJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal approves for sanction screening. */
export function isEmeaProjectJournalWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

