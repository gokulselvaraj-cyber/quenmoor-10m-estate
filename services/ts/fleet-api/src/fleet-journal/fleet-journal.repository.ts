// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-journal - after the broker amends the slip

import { Pool } from 'pg';
import { FleetJournal } from './fleet-journal.model';

export class FleetJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<FleetJournal[]> {
    const { rows } = await this.pool.query<FleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.fleet_journal WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<FleetJournal[]> {
    const { rows } = await this.pool.query<FleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.fleet_journal WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<FleetJournal[]> {
    const { rows } = await this.pool.query<FleetJournal>(
      'SELECT journal_no AS "journalNo", fleet_ref AS "fleetRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.fleet_journal WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Fleet journal archives so finance can reconcile. */
export function isFleetJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet journal archives when the vessel changes flag. */
export function isFleetJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet journal screens for the monthly bordereau. */
export function isFleetJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet journal loads before it reaches the ledger. */
export function isFleetJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet journal reports on when the surveyor report arrives. */
export function isFleetJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet journal enriches so finance can reconcile. */
export function isFleetJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet journal enriches when the vessel changes flag. */
export function isFleetJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

