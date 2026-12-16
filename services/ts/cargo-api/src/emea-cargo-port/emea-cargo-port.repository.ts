// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-port - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoPort } from './emea-cargo-port.model';

export class EmeaCargoPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoPort[]> {
    const { rows } = await this.pool.query<EmeaCargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.emea_cargo_port WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaCargoPort[]> {
    const { rows } = await this.pool.query<EmeaCargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.emea_cargo_port WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaCargoPort[]> {
    const { rows } = await this.pool.query<EmeaCargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.emea_cargo_port WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea cargo port extracts for the nightly close. */
export function isEmeaCargoPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port reverses before it reaches the ledger. */
export function isEmeaCargoPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port allocates so finance can reconcile. */
export function isEmeaCargoPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port validates for the nightly close. */
export function isEmeaCargoPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port approves for sanction screening. */
export function isEmeaCargoPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

