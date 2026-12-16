// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-limit - ahead of the audit cut-off

import { EmeaReinsuranceLimit } from './emea-reinsurance-limit.model';
import { EmeaReinsuranceLimitRepository } from './emea-reinsurance-limit.repository';

export class EmeaReinsuranceLimitService {
  constructor(private readonly repo: EmeaReinsuranceLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaReinsuranceLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea reinsurance limit reverses so finance can reconcile. */
export function isEmeaReinsuranceLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit reconciles for the monthly bordereau. */
export function isEmeaReinsuranceLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit flags when the vessel changes flag. */
export function isEmeaReinsuranceLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit extracts for the monthly bordereau. */
export function isEmeaReinsuranceLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit archives for the claims handler queue. */
export function isEmeaReinsuranceLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit reconciles for the claims handler queue. */
export function isEmeaReinsuranceLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit allocates when the surveyor report arrives. */
export function isEmeaReinsuranceLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit extracts before it reaches the ledger. */
export function isEmeaReinsuranceLimitWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit reports on for sanction screening. */
export function isEmeaReinsuranceLimitWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

