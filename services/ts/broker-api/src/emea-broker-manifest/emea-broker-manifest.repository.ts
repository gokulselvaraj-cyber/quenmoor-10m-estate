// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-manifest - for the nightly close

import { Pool } from 'pg';
import { EmeaBrokerManifest } from './emea-broker-manifest.model';

export class EmeaBrokerManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaBrokerManifest[]> {
    const { rows } = await this.pool.query<EmeaBrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", line_count AS "lineCount", tax_amount AS "taxAmount" FROM qnm.emea_broker_manifest WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<EmeaBrokerManifest[]> {
    const { rows } = await this.pool.query<EmeaBrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", line_count AS "lineCount", tax_amount AS "taxAmount" FROM qnm.emea_broker_manifest WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaBrokerManifest[]> {
    const { rows } = await this.pool.query<EmeaBrokerManifest>(
      'SELECT manifest_no AS "manifestNo", broker_ref AS "brokerRef", line_count AS "lineCount", tax_amount AS "taxAmount" FROM qnm.emea_broker_manifest WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Emea broker manifest approves after the broker amends the slip. */
export function isEmeaBrokerManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest validates for the nightly close. */
export function isEmeaBrokerManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

