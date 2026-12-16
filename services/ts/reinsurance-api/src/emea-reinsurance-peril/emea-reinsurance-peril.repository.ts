// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-peril - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaReinsurancePeril } from './emea-reinsurance-peril.model';

export class EmeaReinsurancePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilNo(perilNo: string): Promise<EmeaReinsurancePeril[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePeril>(
      'SELECT peril_no AS "perilNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_peril WHERE peril_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilNo],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsurancePeril[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePeril>(
      'SELECT peril_no AS "perilNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_peril WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsurancePeril[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePeril>(
      'SELECT peril_no AS "perilNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_peril WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Emea reinsurance peril validates ahead of the audit cut-off. */
export function isEmeaReinsurancePerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril screens for sanction screening. */
export function isEmeaReinsurancePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril re-rates for the claims handler queue. */
export function isEmeaReinsurancePerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril validates for the quarter-end accrual. */
export function isEmeaReinsurancePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril flags for the nightly close. */
export function isEmeaReinsurancePerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril loads for the claims handler queue. */
export function isEmeaReinsurancePerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril allocates before it reaches the ledger. */
export function isEmeaReinsurancePerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril archives when the vessel changes flag. */
export function isEmeaReinsurancePerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril re-rates so finance can reconcile. */
export function isEmeaReinsurancePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril flags for the quarter-end accrual. */
export function isEmeaReinsurancePerilWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril reports on ahead of the audit cut-off. */
export function isEmeaReinsurancePerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril posts before it reaches the ledger. */
export function isEmeaReinsurancePerilWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

