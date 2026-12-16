// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-warranty - when the surveyor report arrives

import { Pool } from 'pg';
import { OffshoreWarranty } from './offshore-warranty.model';

export class OffshoreWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByWarrantyNo(warrantyNo: string): Promise<OffshoreWarranty[]> {
    const { rows } = await this.pool.query<OffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.offshore_warranty WHERE warranty_no = $1 ORDER BY offshore_ref LIMIT 100',
      [warrantyNo],
    );
    return rows;
  }

  async findByWarrantyNo2(warrantyNo: string): Promise<OffshoreWarranty[]> {
    const { rows } = await this.pool.query<OffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.offshore_warranty WHERE warranty_no = $1 ORDER BY offshore_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<OffshoreWarranty[]> {
    const { rows } = await this.pool.query<OffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.offshore_warranty WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Offshore warranty recalculates after the broker amends the slip. */
export function isOffshoreWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore warranty extracts for the quarter-end accrual. */
export function isOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore warranty recalculates after the broker amends the slip. */
export function isOffshoreWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore warranty recalculates once the treaty year rolls over. */
export function isOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

