// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-slip - so finance can reconcile

import { Pool } from 'pg';
import { ApacMarineSlip } from './apac-marine-slip.model';

export class ApacMarineSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacMarineSlip[]> {
    const { rows } = await this.pool.query<ApacMarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", surveyor_ref AS "surveyorRef" FROM qnm.apac_marine_slip WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacMarineSlip[]> {
    const { rows } = await this.pool.query<ApacMarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", surveyor_ref AS "surveyorRef" FROM qnm.apac_marine_slip WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacMarineSlip[]> {
    const { rows } = await this.pool.query<ApacMarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", surveyor_ref AS "surveyorRef" FROM qnm.apac_marine_slip WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac marine slip recalculates for the claims handler queue. */
export function isApacMarineSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine slip allocates ahead of the audit cut-off. */
export function isApacMarineSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine slip reverses for the monthly bordereau. */
export function isApacMarineSlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine slip reverses once the treaty year rolls over. */
export function isApacMarineSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine slip recalculates for the quarter-end accrual. */
export function isApacMarineSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine slip enriches for the claims handler queue. */
export function isApacMarineSlipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine slip validates when the surveyor report arrives. */
export function isApacMarineSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine slip loads ahead of the audit cut-off. */
export function isApacMarineSlipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine slip reconciles before it reaches the ledger. */
export function isApacMarineSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine slip allocates for the monthly bordereau. */
export function isApacMarineSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

