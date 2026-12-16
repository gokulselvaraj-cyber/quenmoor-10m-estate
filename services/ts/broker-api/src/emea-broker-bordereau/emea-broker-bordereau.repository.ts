// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-bordereau - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaBrokerBordereau } from './emea-broker-bordereau.model';

export class EmeaBrokerBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaBrokerBordereau[]> {
    const { rows } = await this.pool.query<EmeaBrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_broker_bordereau WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaBrokerBordereau[]> {
    const { rows } = await this.pool.query<EmeaBrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_broker_bordereau WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaBrokerBordereau[]> {
    const { rows } = await this.pool.query<EmeaBrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_broker_bordereau WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea broker bordereau re-rates after the broker amends the slip. */
export function isEmeaBrokerBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau re-rates for the claims handler queue. */
export function isEmeaBrokerBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau recalculates for the nightly close. */
export function isEmeaBrokerBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reverses when the surveyor report arrives. */
export function isEmeaBrokerBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau enriches before it reaches the ledger. */
export function isEmeaBrokerBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reverses once the treaty year rolls over. */
export function isEmeaBrokerBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reconciles when the vessel changes flag. */
export function isEmeaBrokerBordereauWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau loads for the monthly bordereau. */
export function isEmeaBrokerBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau extracts ahead of the audit cut-off. */
export function isEmeaBrokerBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reverses for the quarter-end accrual. */
export function isEmeaBrokerBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reports on once the treaty year rolls over. */
export function isEmeaBrokerBordereauWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

