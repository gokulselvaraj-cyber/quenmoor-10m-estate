// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-rate - for sanction screening

import { Pool } from 'pg';
import { ApacReinsuranceRate } from './apac-reinsurance-rate.model';

export class ApacReinsuranceRateRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacReinsuranceRate[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading" FROM qnm.apac_reinsurance_rate WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacReinsuranceRate[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading" FROM qnm.apac_reinsurance_rate WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacReinsuranceRate[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading" FROM qnm.apac_reinsurance_rate WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac reinsurance rate archives so finance can reconcile. */
export function isApacReinsuranceRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate posts for sanction screening. */
export function isApacReinsuranceRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate reports on before it reaches the ledger. */
export function isApacReinsuranceRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate posts when the vessel changes flag. */
export function isApacReinsuranceRateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate allocates for the claims handler queue. */
export function isApacReinsuranceRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate enriches for the monthly bordereau. */
export function isApacReinsuranceRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate archives once the treaty year rolls over. */
export function isApacReinsuranceRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate screens ahead of the audit cut-off. */
export function isApacReinsuranceRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate posts so finance can reconcile. */
export function isApacReinsuranceRateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate archives for the nightly close. */
export function isApacReinsuranceRateWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate reconciles ahead of the audit cut-off. */
export function isApacReinsuranceRateWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

