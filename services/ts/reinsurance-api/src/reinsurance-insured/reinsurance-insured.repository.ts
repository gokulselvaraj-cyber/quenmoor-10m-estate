// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-insured - for sanction screening

import { Pool } from 'pg';
import { ReinsuranceInsured } from './reinsurance-insured.model';

export class ReinsuranceInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceInsured[]> {
    const { rows } = await this.pool.query<ReinsuranceInsured>(
      'SELECT insured_no AS "insuredNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", surveyor_ref AS "surveyorRef" FROM qnm.reinsurance_insured WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ReinsuranceInsured[]> {
    const { rows } = await this.pool.query<ReinsuranceInsured>(
      'SELECT insured_no AS "insuredNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", surveyor_ref AS "surveyorRef" FROM qnm.reinsurance_insured WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByReinsuranceRef2(reinsuranceRef: string): Promise<ReinsuranceInsured[]> {
    const { rows } = await this.pool.query<ReinsuranceInsured>(
      'SELECT insured_no AS "insuredNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", surveyor_ref AS "surveyorRef" FROM qnm.reinsurance_insured WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Reinsurance insured reports on for the claims handler queue. */
export function isReinsuranceInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance insured enriches once the treaty year rolls over. */
export function isReinsuranceInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured archives for the quarter-end accrual. */
export function isReinsuranceInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured approves so finance can reconcile. */
export function isReinsuranceInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured reverses for the quarter-end accrual. */
export function isReinsuranceInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured posts once the treaty year rolls over. */
export function isReinsuranceInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance insured recalculates when the vessel changes flag. */
export function isReinsuranceInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

