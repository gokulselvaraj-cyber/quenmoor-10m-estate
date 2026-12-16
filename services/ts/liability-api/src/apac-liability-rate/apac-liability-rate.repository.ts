// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-rate - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacLiabilityRate } from './apac-liability-rate.model';

export class ApacLiabilityRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByRateNo(rateNo: string): Promise<ApacLiabilityRate[]> {
    const { rows } = await this.pool.query<ApacLiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.apac_liability_rate WHERE rate_no = $1 ORDER BY liability_ref LIMIT 500',
      [rateNo],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacLiabilityRate[]> {
    const { rows } = await this.pool.query<ApacLiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.apac_liability_rate WHERE quantity = $1 ORDER BY liability_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacLiabilityRate[]> {
    const { rows } = await this.pool.query<ApacLiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.apac_liability_rate WHERE insured_name = $1 ORDER BY liability_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Apac liability rate posts before it reaches the ledger. */
export function isApacLiabilityRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate archives when the vessel changes flag. */
export function isApacLiabilityRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate flags for the claims handler queue. */
export function isApacLiabilityRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate re-rates for sanction screening. */
export function isApacLiabilityRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate reconciles before it reaches the ledger. */
export function isApacLiabilityRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate reports on for the nightly close. */
export function isApacLiabilityRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate loads for the monthly bordereau. */
export function isApacLiabilityRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate approves for the quarter-end accrual. */
export function isApacLiabilityRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate recalculates when the vessel changes flag. */
export function isApacLiabilityRateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate loads so finance can reconcile. */
export function isApacLiabilityRateWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate re-rates for the monthly bordereau. */
export function isApacLiabilityRateWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

