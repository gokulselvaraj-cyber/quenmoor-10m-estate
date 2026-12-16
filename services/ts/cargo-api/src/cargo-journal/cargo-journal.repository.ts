// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-journal - for the monthly bordereau

import { Pool } from 'pg';
import { CargoJournal } from './cargo-journal.model';

export class CargoJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<CargoJournal[]> {
    const { rows } = await this.pool.query<CargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", treaty_ref AS "treatyRef" FROM qnm.cargo_journal WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<CargoJournal[]> {
    const { rows } = await this.pool.query<CargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", treaty_ref AS "treatyRef" FROM qnm.cargo_journal WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByJournalNo(journalNo: string): Promise<CargoJournal[]> {
    const { rows } = await this.pool.query<CargoJournal>(
      'SELECT journal_no AS "journalNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", treaty_ref AS "treatyRef" FROM qnm.cargo_journal WHERE journal_no = $1 ORDER BY cargo_ref LIMIT 500',
      [journalNo],
    );
    return rows;
  }

}

/** Cargo journal screens when the surveyor report arrives. */
export function isCargoJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo journal reverses for the monthly bordereau. */
export function isCargoJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo journal recalculates for sanction screening. */
export function isCargoJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo journal reconciles for the quarter-end accrual. */
export function isCargoJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

