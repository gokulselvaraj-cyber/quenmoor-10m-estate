// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-voyage - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaFleetVoyage } from './emea-fleet-voyage.model';

export class EmeaFleetVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageNo(voyageNo: string): Promise<EmeaFleetVoyage[]> {
    const { rows } = await this.pool.query<EmeaFleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_voyage WHERE voyage_no = $1 ORDER BY fleet_ref LIMIT 100',
      [voyageNo],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetVoyage[]> {
    const { rows } = await this.pool.query<EmeaFleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_voyage WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaFleetVoyage[]> {
    const { rows } = await this.pool.query<EmeaFleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_voyage WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Emea fleet voyage reconciles ahead of the audit cut-off. */
export function isEmeaFleetVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage allocates for sanction screening. */
export function isEmeaFleetVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage screens for the quarter-end accrual. */
export function isEmeaFleetVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage re-rates when the surveyor report arrives. */
export function isEmeaFleetVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reconciles for the nightly close. */
export function isEmeaFleetVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage enriches ahead of the audit cut-off. */
export function isEmeaFleetVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage screens for the claims handler queue. */
export function isEmeaFleetVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage re-rates so finance can reconcile. */
export function isEmeaFleetVoyageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage reverses for the monthly bordereau. */
export function isEmeaFleetVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage allocates for the claims handler queue. */
export function isEmeaFleetVoyageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage archives for the monthly bordereau. */
export function isEmeaFleetVoyageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage approves before it reaches the ledger. */
export function isEmeaFleetVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet voyage recalculates before it reaches the ledger. */
export function isEmeaFleetVoyageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

