// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-surveyor - once the treaty year rolls over

import { Pool } from 'pg';
import { CargoSurveyor } from './cargo-surveyor.model';

export class CargoSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorNo(surveyorNo: string): Promise<CargoSurveyor[]> {
    const { rows } = await this.pool.query<CargoSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.cargo_surveyor WHERE surveyor_no = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<CargoSurveyor[]> {
    const { rows } = await this.pool.query<CargoSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.cargo_surveyor WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findBySurveyorNo2(surveyorNo: string): Promise<CargoSurveyor[]> {
    const { rows } = await this.pool.query<CargoSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.cargo_surveyor WHERE surveyor_no = $1 ORDER BY cargo_ref LIMIT 100',
      [surveyorNo],
    );
    return rows;
  }

}

/** Cargo surveyor posts when the surveyor report arrives. */
export function isCargoSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

