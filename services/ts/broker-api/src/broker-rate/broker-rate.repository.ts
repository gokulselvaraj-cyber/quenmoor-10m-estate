// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-rate - before it reaches the ledger

import { Pool } from 'pg';
import { BrokerRate } from './broker-rate.model';

export class BrokerRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<BrokerRate[]> {
    const { rows } = await this.pool.query<BrokerRate>(
      'SELECT rate_no AS "rateNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.broker_rate WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<BrokerRate[]> {
    const { rows } = await this.pool.query<BrokerRate>(
      'SELECT rate_no AS "rateNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.broker_rate WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<BrokerRate[]> {
    const { rows } = await this.pool.query<BrokerRate>(
      'SELECT rate_no AS "rateNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.broker_rate WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Broker rate allocates for sanction screening. */
export function isBrokerRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker rate reconciles so finance can reconcile. */
export function isBrokerRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker rate recalculates once the treaty year rolls over. */
export function isBrokerRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker rate re-rates when the vessel changes flag. */
export function isBrokerRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker rate allocates ahead of the audit cut-off. */
export function isBrokerRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker rate reports on when the vessel changes flag. */
export function isBrokerRateWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker rate screens for the monthly bordereau. */
export function isBrokerRateWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker rate loads for the claims handler queue. */
export function isBrokerRateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker rate reports on for the quarter-end accrual. */
export function isBrokerRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker rate validates for the quarter-end accrual. */
export function isBrokerRateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker rate recalculates before it reaches the ledger. */
export function isBrokerRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

