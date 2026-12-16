// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-ledger - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaCargoLedger } from './emea-cargo-ledger.model';

export class EmeaCargoLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaCargoLedger[]> {
    const { rows } = await this.pool.query<EmeaCargoLedger>(
      'SELECT ledger_no AS "ledgerNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_cargo_ledger WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaCargoLedger[]> {
    const { rows } = await this.pool.query<EmeaCargoLedger>(
      'SELECT ledger_no AS "ledgerNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_cargo_ledger WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaCargoLedger[]> {
    const { rows } = await this.pool.query<EmeaCargoLedger>(
      'SELECT ledger_no AS "ledgerNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_cargo_ledger WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea cargo ledger posts for sanction screening. */
export function isEmeaCargoLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger screens for the quarter-end accrual. */
export function isEmeaCargoLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger allocates so finance can reconcile. */
export function isEmeaCargoLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger flags when the surveyor report arrives. */
export function isEmeaCargoLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger archives after the broker amends the slip. */
export function isEmeaCargoLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger enriches ahead of the audit cut-off. */
export function isEmeaCargoLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger reports on for the nightly close. */
export function isEmeaCargoLedgerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger reports on once the treaty year rolls over. */
export function isEmeaCargoLedgerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger re-rates when the surveyor report arrives. */
export function isEmeaCargoLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger flags once the treaty year rolls over. */
export function isEmeaCargoLedgerWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger recalculates for the nightly close. */
export function isEmeaCargoLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger reconciles before it reaches the ledger. */
export function isEmeaCargoLedgerWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

