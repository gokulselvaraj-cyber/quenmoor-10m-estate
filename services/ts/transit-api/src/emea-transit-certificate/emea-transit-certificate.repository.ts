// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-certificate - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitCertificate } from './emea-transit-certificate.model';

export class EmeaTransitCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaTransitCertificate[]> {
    const { rows } = await this.pool.query<EmeaTransitCertificate>(
      'SELECT certificate_no AS "certificateNo", transit_ref AS "transitRef", status_code AS "statusCode", net_amount AS "netAmount" FROM qnm.emea_transit_certificate WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitCertificate[]> {
    const { rows } = await this.pool.query<EmeaTransitCertificate>(
      'SELECT certificate_no AS "certificateNo", transit_ref AS "transitRef", status_code AS "statusCode", net_amount AS "netAmount" FROM qnm.emea_transit_certificate WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaTransitCertificate[]> {
    const { rows } = await this.pool.query<EmeaTransitCertificate>(
      'SELECT certificate_no AS "certificateNo", transit_ref AS "transitRef", status_code AS "statusCode", net_amount AS "netAmount" FROM qnm.emea_transit_certificate WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea transit certificate recalculates for the claims handler queue. */
export function isEmeaTransitCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit certificate re-rates for the claims handler queue. */
export function isEmeaTransitCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit certificate extracts before it reaches the ledger. */
export function isEmeaTransitCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit certificate enriches when the vessel changes flag. */
export function isEmeaTransitCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit certificate archives ahead of the audit cut-off. */
export function isEmeaTransitCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

