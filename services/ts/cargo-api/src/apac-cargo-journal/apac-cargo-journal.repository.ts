// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-journal - for the monthly bordereau

import { Pool } from 'pg';
import { ApacCargoJournal } from './apac-cargo-journal.model';

export class ApacCargoJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacCargoJournal[]> {
    const { rows } = await this.pool.query<ApacCargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_journal WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacCargoJournal[]> {
    const { rows } = await this.pool.query<ApacCargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_journal WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<ApacCargoJournal[]> {
    const { rows } = await this.pool.query<ApacCargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_journal WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Apac cargo journal re-rates for the monthly bordereau. */
export function isApacCargoJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo journal re-rates for the claims handler queue. */
export function isApacCargoJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal posts when the vessel changes flag. */
export function isApacCargoJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal screens before it reaches the ledger. */
export function isApacCargoJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal allocates for the claims handler queue. */
export function isApacCargoJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo journal re-rates once the treaty year rolls over. */
export function isApacCargoJournalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal recalculates when the vessel changes flag. */
export function isApacCargoJournalWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo journal posts before it reaches the ledger. */
export function isApacCargoJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal screens once the treaty year rolls over. */
export function isApacCargoJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

