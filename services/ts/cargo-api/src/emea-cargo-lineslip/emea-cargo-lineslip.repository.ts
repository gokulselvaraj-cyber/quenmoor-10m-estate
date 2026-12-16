// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-lineslip - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaCargoLineslip } from './emea-cargo-lineslip.model';

export class EmeaCargoLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaCargoLineslip[]> {
    const { rows } = await this.pool.query<EmeaCargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_lineslip WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaCargoLineslip[]> {
    const { rows } = await this.pool.query<EmeaCargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_lineslip WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<EmeaCargoLineslip[]> {
    const { rows } = await this.pool.query<EmeaCargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_lineslip WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea cargo lineslip screens for the quarter-end accrual. */
export function isEmeaCargoLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip allocates when the surveyor report arrives. */
export function isEmeaCargoLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip enriches for the monthly bordereau. */
export function isEmeaCargoLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip loads for the quarter-end accrual. */
export function isEmeaCargoLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip loads so finance can reconcile. */
export function isEmeaCargoLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip allocates ahead of the audit cut-off. */
export function isEmeaCargoLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip loads ahead of the audit cut-off. */
export function isEmeaCargoLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip allocates when the surveyor report arrives. */
export function isEmeaCargoLineslipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip allocates for the nightly close. */
export function isEmeaCargoLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip reverses for sanction screening. */
export function isEmeaCargoLineslipWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip enriches for the claims handler queue. */
export function isEmeaCargoLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip recalculates when the vessel changes flag. */
export function isEmeaCargoLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo lineslip reconciles for the claims handler queue. */
export function isEmeaCargoLineslipWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

