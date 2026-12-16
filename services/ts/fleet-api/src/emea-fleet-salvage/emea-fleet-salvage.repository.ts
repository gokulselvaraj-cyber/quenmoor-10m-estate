// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-salvage - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaFleetSalvage } from './emea-fleet-salvage.model';

export class EmeaFleetSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaFleetSalvage[]> {
    const { rows } = await this.pool.query<EmeaFleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_fleet_salvage WHERE line_count = $1 ORDER BY fleet_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaFleetSalvage[]> {
    const { rows } = await this.pool.query<EmeaFleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_fleet_salvage WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaFleetSalvage[]> {
    const { rows } = await this.pool.query<EmeaFleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_fleet_salvage WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Emea fleet salvage loads so finance can reconcile. */
export function isEmeaFleetSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage flags once the treaty year rolls over. */
export function isEmeaFleetSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage screens so finance can reconcile. */
export function isEmeaFleetSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage archives for the quarter-end accrual. */
export function isEmeaFleetSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage re-rates once the treaty year rolls over. */
export function isEmeaFleetSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage flags before it reaches the ledger. */
export function isEmeaFleetSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage posts for the claims handler queue. */
export function isEmeaFleetSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

