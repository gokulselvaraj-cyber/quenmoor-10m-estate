// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-document - when the vessel changes flag

import { Pool } from 'pg';
import { CargoDocument } from './cargo-document.model';

export class CargoDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<CargoDocument[]> {
    const { rows } = await this.pool.query<CargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", created_by AS "createdBy" FROM qnm.cargo_document WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<CargoDocument[]> {
    const { rows } = await this.pool.query<CargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", created_by AS "createdBy" FROM qnm.cargo_document WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<CargoDocument[]> {
    const { rows } = await this.pool.query<CargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", created_by AS "createdBy" FROM qnm.cargo_document WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Cargo document screens so finance can reconcile. */
export function isCargoDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document reconciles after the broker amends the slip. */
export function isCargoDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo document approves once the treaty year rolls over. */
export function isCargoDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo document enriches before it reaches the ledger. */
export function isCargoDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document approves after the broker amends the slip. */
export function isCargoDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document reports on for the monthly bordereau. */
export function isCargoDocumentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

