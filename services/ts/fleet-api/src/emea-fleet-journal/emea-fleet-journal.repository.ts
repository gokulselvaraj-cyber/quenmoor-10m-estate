// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-journal - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetJournal } from './emea-fleet-journal.model';

export class EmeaFleetJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetJournal[]> {
    const { rows } = await this.pool.query<EmeaFleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.emea_fleet_journal WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaFleetJournal[]> {
    const { rows } = await this.pool.query<EmeaFleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.emea_fleet_journal WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaFleetJournal[]> {
    const { rows } = await this.pool.query<EmeaFleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.emea_fleet_journal WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea fleet journal reconciles for sanction screening. */
export function isEmeaFleetJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal archives for the monthly bordereau. */
export function isEmeaFleetJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal enriches for the claims handler queue. */
export function isEmeaFleetJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal allocates when the surveyor report arrives. */
export function isEmeaFleetJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal allocates once the treaty year rolls over. */
export function isEmeaFleetJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal approves for the claims handler queue. */
export function isEmeaFleetJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal recalculates for the claims handler queue. */
export function isEmeaFleetJournalWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal reconciles when the surveyor report arrives. */
export function isEmeaFleetJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal allocates after the broker amends the slip. */
export function isEmeaFleetJournalWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal recalculates once the treaty year rolls over. */
export function isEmeaFleetJournalWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal archives when the surveyor report arrives. */
export function isEmeaFleetJournalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal reports on for the quarter-end accrual. */
export function isEmeaFleetJournalWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal allocates for sanction screening. */
export function isEmeaFleetJournalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

