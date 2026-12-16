// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-bordereau - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerBordereau } from './broker-bordereau.model';

export class BrokerBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<BrokerBordereau[]> {
    const { rows } = await this.pool.query<BrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", surveyor_ref AS "surveyorRef" FROM qnm.broker_bordereau WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<BrokerBordereau[]> {
    const { rows } = await this.pool.query<BrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", surveyor_ref AS "surveyorRef" FROM qnm.broker_bordereau WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<BrokerBordereau[]> {
    const { rows } = await this.pool.query<BrokerBordereau>(
      'SELECT bordereau_no AS "bordereauNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", surveyor_ref AS "surveyorRef" FROM qnm.broker_bordereau WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Broker bordereau recalculates once the treaty year rolls over. */
export function isBrokerBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

