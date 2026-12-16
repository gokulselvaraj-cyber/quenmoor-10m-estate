// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-settlement - when the surveyor report arrives

import { Pool } from 'pg';
import { CargoSettlement } from './cargo-settlement.model';

export class CargoSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<CargoSettlement[]> {
    const { rows } = await this.pool.query<CargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.cargo_settlement WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoSettlement[]> {
    const { rows } = await this.pool.query<CargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.cargo_settlement WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<CargoSettlement[]> {
    const { rows } = await this.pool.query<CargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.cargo_settlement WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Cargo settlement loads for the quarter-end accrual. */
export function isCargoSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement validates once the treaty year rolls over. */
export function isCargoSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

