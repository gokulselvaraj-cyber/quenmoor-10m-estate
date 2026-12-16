// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-document - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerDocument } from './emea-broker-document.model';

export class EmeaBrokerDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerDocument[]> {
    const { rows } = await this.pool.query<EmeaBrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", effective_date AS "effectiveDate" FROM qnm.emea_broker_document WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaBrokerDocument[]> {
    const { rows } = await this.pool.query<EmeaBrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", effective_date AS "effectiveDate" FROM qnm.emea_broker_document WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaBrokerDocument[]> {
    const { rows } = await this.pool.query<EmeaBrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", effective_date AS "effectiveDate" FROM qnm.emea_broker_document WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea broker document reports on so finance can reconcile. */
export function isEmeaBrokerDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document screens for the monthly bordereau. */
export function isEmeaBrokerDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document screens before it reaches the ledger. */
export function isEmeaBrokerDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

