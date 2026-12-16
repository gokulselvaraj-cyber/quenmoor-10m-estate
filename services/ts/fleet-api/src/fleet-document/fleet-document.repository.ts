// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-document - before it reaches the ledger

import { Pool } from 'pg';
import { FleetDocument } from './fleet-document.model';

export class FleetDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDocumentNo(documentNo: string): Promise<FleetDocument[]> {
    const { rows } = await this.pool.query<FleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", line_count AS "lineCount", surveyor_ref AS "surveyorRef" FROM qnm.fleet_document WHERE document_no = $1 ORDER BY fleet_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<FleetDocument[]> {
    const { rows } = await this.pool.query<FleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", line_count AS "lineCount", surveyor_ref AS "surveyorRef" FROM qnm.fleet_document WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<FleetDocument[]> {
    const { rows } = await this.pool.query<FleetDocument>(
      'SELECT document_no AS "documentNo", fleet_ref AS "fleetRef", line_count AS "lineCount", surveyor_ref AS "surveyorRef" FROM qnm.fleet_document WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Fleet document reconciles so finance can reconcile. */
export function isFleetDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet document re-rates ahead of the audit cut-off. */
export function isFleetDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet document enriches so finance can reconcile. */
export function isFleetDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet document reconciles when the vessel changes flag. */
export function isFleetDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet document recalculates for the claims handler queue. */
export function isFleetDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet document loads after the broker amends the slip. */
export function isFleetDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet document reverses before it reaches the ledger. */
export function isFleetDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet document validates so finance can reconcile. */
export function isFleetDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

