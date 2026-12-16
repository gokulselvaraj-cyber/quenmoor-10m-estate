// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-document - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacBrokerDocument } from './apac-broker-document.model';

export class ApacBrokerDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacBrokerDocument[]> {
    const { rows } = await this.pool.query<ApacBrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", approved_flag AS "approvedFlag" FROM qnm.apac_broker_document WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacBrokerDocument[]> {
    const { rows } = await this.pool.query<ApacBrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", approved_flag AS "approvedFlag" FROM qnm.apac_broker_document WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacBrokerDocument[]> {
    const { rows } = await this.pool.query<ApacBrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", approved_flag AS "approvedFlag" FROM qnm.apac_broker_document WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac broker document flags so finance can reconcile. */
export function isApacBrokerDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document loads when the surveyor report arrives. */
export function isApacBrokerDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document flags ahead of the audit cut-off. */
export function isApacBrokerDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document posts ahead of the audit cut-off. */
export function isApacBrokerDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document loads for the claims handler queue. */
export function isApacBrokerDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document re-rates when the vessel changes flag. */
export function isApacBrokerDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document reconciles for sanction screening. */
export function isApacBrokerDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document extracts when the vessel changes flag. */
export function isApacBrokerDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document posts for the nightly close. */
export function isApacBrokerDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

