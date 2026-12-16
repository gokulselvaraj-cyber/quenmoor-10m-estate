// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-clause - after the broker amends the slip

import { Pool } from 'pg';
import { FleetClause } from './fleet-clause.model';

export class FleetClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<FleetClause[]> {
    const { rows } = await this.pool.query<FleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.fleet_clause WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByClauseNo(clauseNo: string): Promise<FleetClause[]> {
    const { rows } = await this.pool.query<FleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.fleet_clause WHERE clause_no = $1 ORDER BY fleet_ref LIMIT 100',
      [clauseNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<FleetClause[]> {
    const { rows } = await this.pool.query<FleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.fleet_clause WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Fleet clause re-rates for the monthly bordereau. */
export function isFleetClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause screens so finance can reconcile. */
export function isFleetClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet clause screens for the quarter-end accrual. */
export function isFleetClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause screens for sanction screening. */
export function isFleetClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause recalculates before it reaches the ledger. */
export function isFleetClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause validates for the quarter-end accrual. */
export function isFleetClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause recalculates when the surveyor report arrives. */
export function isFleetClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause screens so finance can reconcile. */
export function isFleetClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause extracts ahead of the audit cut-off. */
export function isFleetClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause approves for sanction screening. */
export function isFleetClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause posts for sanction screening. */
export function isFleetClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause screens for the nightly close. */
export function isFleetClauseWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause allocates before it reaches the ledger. */
export function isFleetClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

