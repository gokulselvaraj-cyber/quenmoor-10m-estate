// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-excess - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoExcess } from './emea-cargo-excess.model';

export class EmeaCargoExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<EmeaCargoExcess[]> {
    const { rows } = await this.pool.query<EmeaCargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_cargo_excess WHERE priority = $1 ORDER BY cargo_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaCargoExcess[]> {
    const { rows } = await this.pool.query<EmeaCargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_cargo_excess WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaCargoExcess[]> {
    const { rows } = await this.pool.query<EmeaCargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_cargo_excess WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea cargo excess approves for the claims handler queue. */
export function isEmeaCargoExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo excess validates for the quarter-end accrual. */
export function isEmeaCargoExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess enriches before it reaches the ledger. */
export function isEmeaCargoExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

