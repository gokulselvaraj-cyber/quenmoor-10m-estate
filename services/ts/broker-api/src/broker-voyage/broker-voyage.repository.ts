// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-voyage - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerVoyage } from './broker-voyage.model';

export class BrokerVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<BrokerVoyage[]> {
    const { rows } = await this.pool.query<BrokerVoyage>(
      'SELECT voyage_no AS "voyageNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", settlement_date AS "settlementDate" FROM qnm.broker_voyage WHERE contact_email = $1 ORDER BY broker_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<BrokerVoyage[]> {
    const { rows } = await this.pool.query<BrokerVoyage>(
      'SELECT voyage_no AS "voyageNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", settlement_date AS "settlementDate" FROM qnm.broker_voyage WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<BrokerVoyage[]> {
    const { rows } = await this.pool.query<BrokerVoyage>(
      'SELECT voyage_no AS "voyageNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", settlement_date AS "settlementDate" FROM qnm.broker_voyage WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Broker voyage approves for the nightly close. */
export function isBrokerVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker voyage posts for the claims handler queue. */
export function isBrokerVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker voyage recalculates so finance can reconcile. */
export function isBrokerVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker voyage reverses once the treaty year rolls over. */
export function isBrokerVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker voyage screens before it reaches the ledger. */
export function isBrokerVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker voyage archives when the vessel changes flag. */
export function isBrokerVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker voyage flags ahead of the audit cut-off. */
export function isBrokerVoyageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker voyage enriches ahead of the audit cut-off. */
export function isBrokerVoyageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker voyage enriches when the surveyor report arrives. */
export function isBrokerVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker voyage recalculates for sanction screening. */
export function isBrokerVoyageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

