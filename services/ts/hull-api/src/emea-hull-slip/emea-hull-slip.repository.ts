// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-slip - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaHullSlip } from './emea-hull-slip.model';

export class EmeaHullSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaHullSlip[]> {
    const { rows } = await this.pool.query<EmeaHullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", insured_name AS "insuredName" FROM qnm.emea_hull_slip WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<EmeaHullSlip[]> {
    const { rows } = await this.pool.query<EmeaHullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", insured_name AS "insuredName" FROM qnm.emea_hull_slip WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaHullSlip[]> {
    const { rows } = await this.pool.query<EmeaHullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", insured_name AS "insuredName" FROM qnm.emea_hull_slip WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea hull slip extracts for sanction screening. */
export function isEmeaHullSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip flags after the broker amends the slip. */
export function isEmeaHullSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip re-rates for the claims handler queue. */
export function isEmeaHullSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip posts before it reaches the ledger. */
export function isEmeaHullSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip reconciles for the quarter-end accrual. */
export function isEmeaHullSlipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull slip allocates for the claims handler queue. */
export function isEmeaHullSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

