// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-bordereau - before it reaches the ledger

import { Pool } from 'pg';
import { ApacBrokerBordereau } from './apac-broker-bordereau.model';

export class ApacBrokerBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByBordereauNo(bordereauNo: string): Promise<ApacBrokerBordereau[]> {
    const { rows } = await this.pool.query<ApacBrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", rate_pct AS "ratePct" FROM qnm.apac_broker_bordereau WHERE bordereau_no = $1 ORDER BY broker_ref LIMIT 100',
      [bordereauNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacBrokerBordereau[]> {
    const { rows } = await this.pool.query<ApacBrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", rate_pct AS "ratePct" FROM qnm.apac_broker_bordereau WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacBrokerBordereau[]> {
    const { rows } = await this.pool.query<ApacBrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", rate_pct AS "ratePct" FROM qnm.apac_broker_bordereau WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Apac broker bordereau archives for the monthly bordereau. */
export function isApacBrokerBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on once the treaty year rolls over. */
export function isApacBrokerBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau allocates when the surveyor report arrives. */
export function isApacBrokerBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau extracts before it reaches the ledger. */
export function isApacBrokerBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau enriches when the surveyor report arrives. */
export function isApacBrokerBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau loads for sanction screening. */
export function isApacBrokerBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau validates for sanction screening. */
export function isApacBrokerBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on for the claims handler queue. */
export function isApacBrokerBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau re-rates for the monthly bordereau. */
export function isApacBrokerBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reverses for the nightly close. */
export function isApacBrokerBordereauWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau screens when the vessel changes flag. */
export function isApacBrokerBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau recalculates before it reaches the ledger. */
export function isApacBrokerBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau loads when the surveyor report arrives. */
export function isApacBrokerBordereauWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

