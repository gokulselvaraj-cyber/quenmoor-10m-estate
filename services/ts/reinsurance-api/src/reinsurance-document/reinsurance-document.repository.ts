// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-document - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceDocument } from './reinsurance-document.model';

export class ReinsuranceDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ReinsuranceDocument[]> {
    const { rows } = await this.pool.query<ReinsuranceDocument>(
      'SELECT document_no AS "documentNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_document WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ReinsuranceDocument[]> {
    const { rows } = await this.pool.query<ReinsuranceDocument>(
      'SELECT document_no AS "documentNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_document WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ReinsuranceDocument[]> {
    const { rows } = await this.pool.query<ReinsuranceDocument>(
      'SELECT document_no AS "documentNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_document WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Reinsurance document flags when the vessel changes flag. */
export function isReinsuranceDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document reverses when the vessel changes flag. */
export function isReinsuranceDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance document validates before it reaches the ledger. */
export function isReinsuranceDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document enriches before it reaches the ledger. */
export function isReinsuranceDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document screens after the broker amends the slip. */
export function isReinsuranceDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance document flags for the nightly close. */
export function isReinsuranceDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document recalculates so finance can reconcile. */
export function isReinsuranceDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document reconciles once the treaty year rolls over. */
export function isReinsuranceDocumentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance document enriches before it reaches the ledger. */
export function isReinsuranceDocumentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document enriches when the surveyor report arrives. */
export function isReinsuranceDocumentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

