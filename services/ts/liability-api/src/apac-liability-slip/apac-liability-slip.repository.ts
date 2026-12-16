// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-slip - for the monthly bordereau

import { Pool } from 'pg';
import { ApacLiabilitySlip } from './apac-liability-slip.model';

export class ApacLiabilitySlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacLiabilitySlip[]> {
    const { rows } = await this.pool.query<ApacLiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_liability_slip WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findBySlipNo(slipNo: string): Promise<ApacLiabilitySlip[]> {
    const { rows } = await this.pool.query<ApacLiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_liability_slip WHERE slip_no = $1 ORDER BY liability_ref LIMIT 500',
      [slipNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacLiabilitySlip[]> {
    const { rows } = await this.pool.query<ApacLiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_liability_slip WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac liability slip flags for the nightly close. */
export function isApacLiabilitySlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip loads so finance can reconcile. */
export function isApacLiabilitySlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability slip approves for the nightly close. */
export function isApacLiabilitySlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability slip approves for the claims handler queue. */
export function isApacLiabilitySlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

