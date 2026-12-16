// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-treaty - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaCargoTreaty } from './emea-cargo-treaty.model';

export class EmeaCargoTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaCargoTreaty[]> {
    const { rows } = await this.pool.query<EmeaCargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", port_of_discharge AS "portOfDischarge" FROM qnm.emea_cargo_treaty WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaCargoTreaty[]> {
    const { rows } = await this.pool.query<EmeaCargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", port_of_discharge AS "portOfDischarge" FROM qnm.emea_cargo_treaty WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaCargoTreaty[]> {
    const { rows } = await this.pool.query<EmeaCargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", port_of_discharge AS "portOfDischarge" FROM qnm.emea_cargo_treaty WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea cargo treaty enriches once the treaty year rolls over. */
export function isEmeaCargoTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty re-rates for the quarter-end accrual. */
export function isEmeaCargoTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty reports on for the claims handler queue. */
export function isEmeaCargoTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty loads for the nightly close. */
export function isEmeaCargoTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty archives when the surveyor report arrives. */
export function isEmeaCargoTreatyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty approves when the vessel changes flag. */
export function isEmeaCargoTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty validates when the vessel changes flag. */
export function isEmeaCargoTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty approves when the vessel changes flag. */
export function isEmeaCargoTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty reconciles for sanction screening. */
export function isEmeaCargoTreatyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty extracts for the monthly bordereau. */
export function isEmeaCargoTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty screens for the nightly close. */
export function isEmeaCargoTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty reconciles for the nightly close. */
export function isEmeaCargoTreatyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

