// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-surveyor - for the nightly close

import { Pool } from 'pg';
import { EmeaCargoSurveyor } from './emea-cargo-surveyor.model';

export class EmeaCargoSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoSurveyor[]> {
    const { rows } = await this.pool.query<EmeaCargoSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.emea_cargo_surveyor WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaCargoSurveyor[]> {
    const { rows } = await this.pool.query<EmeaCargoSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.emea_cargo_surveyor WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaCargoSurveyor[]> {
    const { rows } = await this.pool.query<EmeaCargoSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.emea_cargo_surveyor WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea cargo surveyor flags when the vessel changes flag. */
export function isEmeaCargoSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor flags for the claims handler queue. */
export function isEmeaCargoSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor allocates for the nightly close. */
export function isEmeaCargoSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor screens when the vessel changes flag. */
export function isEmeaCargoSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor re-rates for the quarter-end accrual. */
export function isEmeaCargoSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor allocates when the vessel changes flag. */
export function isEmeaCargoSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor extracts once the treaty year rolls over. */
export function isEmeaCargoSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor loads for sanction screening. */
export function isEmeaCargoSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor reverses for sanction screening. */
export function isEmeaCargoSurveyorWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor reverses so finance can reconcile. */
export function isEmeaCargoSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor re-rates for the quarter-end accrual. */
export function isEmeaCargoSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor loads for the quarter-end accrual. */
export function isEmeaCargoSurveyorWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor extracts for the claims handler queue. */
export function isEmeaCargoSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

