// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-manifest - so finance can reconcile

import { Pool } from 'pg';
import { EmeaInlandManifest } from './emea-inland-manifest.model';

export class EmeaInlandManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaInlandManifest[]> {
    const { rows } = await this.pool.query<EmeaInlandManifest>(
      'SELECT manifest_no AS "manifestNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.emea_inland_manifest WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaInlandManifest[]> {
    const { rows } = await this.pool.query<EmeaInlandManifest>(
      'SELECT manifest_no AS "manifestNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.emea_inland_manifest WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaInlandManifest[]> {
    const { rows } = await this.pool.query<EmeaInlandManifest>(
      'SELECT manifest_no AS "manifestNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.emea_inland_manifest WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea inland manifest validates so finance can reconcile. */
export function isEmeaInlandManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland manifest archives for the monthly bordereau. */
export function isEmeaInlandManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

