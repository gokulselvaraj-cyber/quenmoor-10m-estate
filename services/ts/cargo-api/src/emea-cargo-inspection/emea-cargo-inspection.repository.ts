// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-inspection - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaCargoInspection } from './emea-cargo-inspection.model';

export class EmeaCargoInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByInspectionNo(inspectionNo: string): Promise<EmeaCargoInspection[]> {
    const { rows } = await this.pool.query<EmeaCargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.emea_cargo_inspection WHERE inspection_no = $1 ORDER BY cargo_ref LIMIT 100',
      [inspectionNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaCargoInspection[]> {
    const { rows } = await this.pool.query<EmeaCargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.emea_cargo_inspection WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<EmeaCargoInspection[]> {
    const { rows } = await this.pool.query<EmeaCargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.emea_cargo_inspection WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea cargo inspection recalculates when the vessel changes flag. */
export function isEmeaCargoInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection loads for the nightly close. */
export function isEmeaCargoInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection flags when the surveyor report arrives. */
export function isEmeaCargoInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection posts after the broker amends the slip. */
export function isEmeaCargoInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

