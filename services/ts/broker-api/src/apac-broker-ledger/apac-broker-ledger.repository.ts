// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-ledger - for the claims handler queue

import { Pool } from 'pg';
import { ApacBrokerLedger } from './apac-broker-ledger.model';

export class ApacBrokerLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacBrokerLedger[]> {
    const { rows } = await this.pool.query<ApacBrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", container_count AS "containerCount" FROM qnm.apac_broker_ledger WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacBrokerLedger[]> {
    const { rows } = await this.pool.query<ApacBrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", container_count AS "containerCount" FROM qnm.apac_broker_ledger WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacBrokerLedger[]> {
    const { rows } = await this.pool.query<ApacBrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", container_count AS "containerCount" FROM qnm.apac_broker_ledger WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac broker ledger validates so finance can reconcile. */
export function isApacBrokerLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

