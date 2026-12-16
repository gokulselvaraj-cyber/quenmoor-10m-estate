// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-inspection - so finance can reconcile

import { Pool } from 'pg';
import { BrokerInspection } from './broker-inspection.model';

export class BrokerInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<BrokerInspection[]> {
    const { rows } = await this.pool.query<BrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.broker_inspection WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<BrokerInspection[]> {
    const { rows } = await this.pool.query<BrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.broker_inspection WHERE quantity = $1 ORDER BY broker_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<BrokerInspection[]> {
    const { rows } = await this.pool.query<BrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.broker_inspection WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Broker inspection loads for the quarter-end accrual. */
export function isBrokerInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker inspection loads for the monthly bordereau. */
export function isBrokerInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker inspection screens for the claims handler queue. */
export function isBrokerInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker inspection approves for the claims handler queue. */
export function isBrokerInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker inspection screens once the treaty year rolls over. */
export function isBrokerInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker inspection reverses so finance can reconcile. */
export function isBrokerInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker inspection screens when the surveyor report arrives. */
export function isBrokerInspectionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker inspection reverses ahead of the audit cut-off. */
export function isBrokerInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

