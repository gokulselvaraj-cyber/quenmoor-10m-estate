// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-journal - for the nightly close

import { Pool } from 'pg';
import { EmeaCargoJournal } from './emea-cargo-journal.model';

export class EmeaCargoJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaCargoJournal[]> {
    const { rows } = await this.pool.query<EmeaCargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", priority AS "priority" FROM qnm.emea_cargo_journal WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaCargoJournal[]> {
    const { rows } = await this.pool.query<EmeaCargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", priority AS "priority" FROM qnm.emea_cargo_journal WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<EmeaCargoJournal[]> {
    const { rows } = await this.pool.query<EmeaCargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", priority AS "priority" FROM qnm.emea_cargo_journal WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Emea cargo journal archives for the monthly bordereau. */
export function isEmeaCargoJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo journal loads for the quarter-end accrual. */
export function isEmeaCargoJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo journal enriches for the monthly bordereau. */
export function isEmeaCargoJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo journal archives when the vessel changes flag. */
export function isEmeaCargoJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo journal approves before it reaches the ledger. */
export function isEmeaCargoJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo journal reverses for sanction screening. */
export function isEmeaCargoJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo journal loads before it reaches the ledger. */
export function isEmeaCargoJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

