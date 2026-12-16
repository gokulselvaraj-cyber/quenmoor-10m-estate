// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-inspection - for the claims handler queue

import { Pool } from 'pg';
import { ApacCargoInspection } from './apac-cargo-inspection.model';

export class ApacCargoInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<ApacCargoInspection[]> {
    const { rows } = await this.pool.query<ApacCargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.apac_cargo_inspection WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacCargoInspection[]> {
    const { rows } = await this.pool.query<ApacCargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.apac_cargo_inspection WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCargoRef2(cargoRef: string): Promise<ApacCargoInspection[]> {
    const { rows } = await this.pool.query<ApacCargoInspection>(
      'SELECT inspection_no AS "inspectionNo", cargo_ref AS "cargoRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.apac_cargo_inspection WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Apac cargo inspection recalculates once the treaty year rolls over. */
export function isApacCargoInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection reverses when the surveyor report arrives. */
export function isApacCargoInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection posts for the claims handler queue. */
export function isApacCargoInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection reverses for the nightly close. */
export function isApacCargoInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection posts for the claims handler queue. */
export function isApacCargoInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection archives once the treaty year rolls over. */
export function isApacCargoInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection re-rates for the nightly close. */
export function isApacCargoInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo inspection posts for the claims handler queue. */
export function isApacCargoInspectionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

