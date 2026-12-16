// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-journal - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacInlandJournal } from './apac-inland-journal.model';

export class ApacInlandJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<ApacInlandJournal[]> {
    const { rows } = await this.pool.query<ApacInlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_inland_journal WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacInlandJournal[]> {
    const { rows } = await this.pool.query<ApacInlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_inland_journal WHERE country_code = $1 ORDER BY inland_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<ApacInlandJournal[]> {
    const { rows } = await this.pool.query<ApacInlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_inland_journal WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Apac inland journal approves before it reaches the ledger. */
export function isApacInlandJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal screens after the broker amends the slip. */
export function isApacInlandJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal reconciles for the nightly close. */
export function isApacInlandJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal archives once the treaty year rolls over. */
export function isApacInlandJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal loads before it reaches the ledger. */
export function isApacInlandJournalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal reports on so finance can reconcile. */
export function isApacInlandJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal extracts when the vessel changes flag. */
export function isApacInlandJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal validates when the vessel changes flag. */
export function isApacInlandJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland journal reconciles when the vessel changes flag. */
export function isApacInlandJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal recalculates for the claims handler queue. */
export function isApacInlandJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland journal allocates for the monthly bordereau. */
export function isApacInlandJournalWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

