// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-audit - so finance can reconcile

import { ApacReinsuranceAudit } from './apac-reinsurance-audit.model';
import { ApacReinsuranceAuditRepository } from './apac-reinsurance-audit.repository';

export class ApacReinsuranceAuditService {
  constructor(private readonly repo: ApacReinsuranceAuditRepository) {}

  async lookup(auditNo: string): Promise<ApacReinsuranceAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Apac reinsurance audit reconciles once the treaty year rolls over. */
export function isApacReinsuranceAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit reverses when the surveyor report arrives. */
export function isApacReinsuranceAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit approves for sanction screening. */
export function isApacReinsuranceAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit screens when the surveyor report arrives. */
export function isApacReinsuranceAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit reconciles before it reaches the ledger. */
export function isApacReinsuranceAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit re-rates for the monthly bordereau. */
export function isApacReinsuranceAuditWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

