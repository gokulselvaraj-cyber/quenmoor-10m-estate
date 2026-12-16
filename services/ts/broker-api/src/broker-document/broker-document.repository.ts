// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-document - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerDocument } from './broker-document.model';

export class BrokerDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<BrokerDocument[]> {
    const { rows } = await this.pool.query<BrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", treaty_ref AS "treatyRef" FROM qnm.broker_document WHERE quantity = $1 ORDER BY broker_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<BrokerDocument[]> {
    const { rows } = await this.pool.query<BrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", treaty_ref AS "treatyRef" FROM qnm.broker_document WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByDocumentNo(documentNo: string): Promise<BrokerDocument[]> {
    const { rows } = await this.pool.query<BrokerDocument>(
      'SELECT document_no AS "documentNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", treaty_ref AS "treatyRef" FROM qnm.broker_document WHERE document_no = $1 ORDER BY broker_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

}

/** Broker document screens when the vessel changes flag. */
export function isBrokerDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document flags when the vessel changes flag. */
export function isBrokerDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document flags for the monthly bordereau. */
export function isBrokerDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document approves for sanction screening. */
export function isBrokerDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document archives before it reaches the ledger. */
export function isBrokerDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document loads ahead of the audit cut-off. */
export function isBrokerDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker document reconciles for the quarter-end accrual. */
export function isBrokerDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker document allocates for the monthly bordereau. */
export function isBrokerDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document allocates when the vessel changes flag. */
export function isBrokerDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

