// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-carrier - for the monthly bordereau

import { Pool } from 'pg';
import { ApacReinsuranceCarrier } from './apac-reinsurance-carrier.model';

export class ApacReinsuranceCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ApacReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_carrier WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_carrier WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_carrier WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac reinsurance carrier extracts for the monthly bordereau. */
export function isApacReinsuranceCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier enriches once the treaty year rolls over. */
export function isApacReinsuranceCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier flags when the surveyor report arrives. */
export function isApacReinsuranceCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier allocates ahead of the audit cut-off. */
export function isApacReinsuranceCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier flags after the broker amends the slip. */
export function isApacReinsuranceCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier flags so finance can reconcile. */
export function isApacReinsuranceCarrierWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance carrier flags before it reaches the ledger. */
export function isApacReinsuranceCarrierWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

