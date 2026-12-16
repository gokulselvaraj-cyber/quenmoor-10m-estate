// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-document - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacFleetDocument } from './apac-fleet-document.model';

export class ApacFleetDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ApacFleetDocument[]> {
    const { rows } = await this.pool.query<ApacFleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_fleet_document WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacFleetDocument[]> {
    const { rows } = await this.pool.query<ApacFleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_fleet_document WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<ApacFleetDocument[]> {
    const { rows } = await this.pool.query<ApacFleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_fleet_document WHERE created_by = $1 ORDER BY fleet_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Apac fleet document reconciles for the monthly bordereau. */
export function isApacFleetDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document flags before it reaches the ledger. */
export function isApacFleetDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document screens for the quarter-end accrual. */
export function isApacFleetDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document loads for the claims handler queue. */
export function isApacFleetDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document reconciles for the claims handler queue. */
export function isApacFleetDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

