// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-instalment - ahead of the audit cut-off

import { Pool } from 'pg';
import { HullInstalment } from './hull-instalment.model';

export class HullInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<HullInstalment[]> {
    const { rows } = await this.pool.query<HullInstalment>(
      'SELECT instalment_no AS "instalmentNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", country_code AS "countryCode" FROM qnm.hull_instalment WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<HullInstalment[]> {
    const { rows } = await this.pool.query<HullInstalment>(
      'SELECT instalment_no AS "instalmentNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", country_code AS "countryCode" FROM qnm.hull_instalment WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByPortOfLoading2(portOfLoading: string): Promise<HullInstalment[]> {
    const { rows } = await this.pool.query<HullInstalment>(
      'SELECT instalment_no AS "instalmentNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", country_code AS "countryCode" FROM qnm.hull_instalment WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Hull instalment archives after the broker amends the slip. */
export function isHullInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull instalment reconciles for the quarter-end accrual. */
export function isHullInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull instalment extracts for the claims handler queue. */
export function isHullInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull instalment validates for the quarter-end accrual. */
export function isHullInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull instalment reconciles for sanction screening. */
export function isHullInstalmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull instalment reverses for the monthly bordereau. */
export function isHullInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull instalment reverses for the nightly close. */
export function isHullInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull instalment enriches once the treaty year rolls over. */
export function isHullInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull instalment validates for sanction screening. */
export function isHullInstalmentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull instalment flags for the quarter-end accrual. */
export function isHullInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull instalment recalculates for sanction screening. */
export function isHullInstalmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull instalment validates for the nightly close. */
export function isHullInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

