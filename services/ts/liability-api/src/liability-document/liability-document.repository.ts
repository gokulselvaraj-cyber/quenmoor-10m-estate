// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-document - for the nightly close

import { Pool } from 'pg';
import { LiabilityDocument } from './liability-document.model';

export class LiabilityDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityDocument[]> {
    const { rows } = await this.pool.query<LiabilityDocument>(
      'SELECT document_no AS "documentNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.liability_document WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<LiabilityDocument[]> {
    const { rows } = await this.pool.query<LiabilityDocument>(
      'SELECT document_no AS "documentNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.liability_document WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByDocumentNo(documentNo: string): Promise<LiabilityDocument[]> {
    const { rows } = await this.pool.query<LiabilityDocument>(
      'SELECT document_no AS "documentNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.liability_document WHERE document_no = $1 ORDER BY liability_ref LIMIT 500',
      [documentNo],
    );
    return rows;
  }

}

/** Liability document reports on so finance can reconcile. */
export function isLiabilityDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document posts after the broker amends the slip. */
export function isLiabilityDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document reports on for the monthly bordereau. */
export function isLiabilityDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document extracts once the treaty year rolls over. */
export function isLiabilityDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document approves for the nightly close. */
export function isLiabilityDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document loads once the treaty year rolls over. */
export function isLiabilityDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document flags for the quarter-end accrual. */
export function isLiabilityDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability document validates so finance can reconcile. */
export function isLiabilityDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability document approves after the broker amends the slip. */
export function isLiabilityDocumentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document reconciles for the monthly bordereau. */
export function isLiabilityDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document loads after the broker amends the slip. */
export function isLiabilityDocumentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

