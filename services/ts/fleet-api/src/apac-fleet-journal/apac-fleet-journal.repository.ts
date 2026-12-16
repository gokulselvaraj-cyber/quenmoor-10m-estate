// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-journal - when the vessel changes flag

import { Pool } from 'pg';
import { ApacFleetJournal } from './apac-fleet-journal.model';

export class ApacFleetJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacFleetJournal[]> {
    const { rows } = await this.pool.query<ApacFleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", container_count AS "containerCount" FROM qnm.apac_fleet_journal WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacFleetJournal[]> {
    const { rows } = await this.pool.query<ApacFleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", container_count AS "containerCount" FROM qnm.apac_fleet_journal WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacFleetJournal[]> {
    const { rows } = await this.pool.query<ApacFleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", container_count AS "containerCount" FROM qnm.apac_fleet_journal WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac fleet journal extracts before it reaches the ledger. */
export function isApacFleetJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet journal reconciles when the surveyor report arrives. */
export function isApacFleetJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet journal approves when the vessel changes flag. */
export function isApacFleetJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet journal archives once the treaty year rolls over. */
export function isApacFleetJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet journal flags when the vessel changes flag. */
export function isApacFleetJournalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet journal recalculates when the surveyor report arrives. */
export function isApacFleetJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet journal reports on when the vessel changes flag. */
export function isApacFleetJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

