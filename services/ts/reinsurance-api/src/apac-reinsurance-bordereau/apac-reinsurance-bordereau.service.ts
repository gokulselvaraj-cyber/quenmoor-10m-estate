// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-bordereau - when the vessel changes flag

import { ApacReinsuranceBordereau } from './apac-reinsurance-bordereau.model';
import { ApacReinsuranceBordereauRepository } from './apac-reinsurance-bordereau.repository';

export class ApacReinsuranceBordereauService {
  constructor(private readonly repo: ApacReinsuranceBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacReinsuranceBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac reinsurance bordereau reverses before it reaches the ledger. */
export function isApacReinsuranceBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau flags ahead of the audit cut-off. */
export function isApacReinsuranceBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau posts for the claims handler queue. */
export function isApacReinsuranceBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau posts for the monthly bordereau. */
export function isApacReinsuranceBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau flags when the surveyor report arrives. */
export function isApacReinsuranceBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau reports on so finance can reconcile. */
export function isApacReinsuranceBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau reports on after the broker amends the slip. */
export function isApacReinsuranceBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau screens for the monthly bordereau. */
export function isApacReinsuranceBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau validates once the treaty year rolls over. */
export function isApacReinsuranceBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau enriches for sanction screening. */
export function isApacReinsuranceBordereauWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau enriches for the claims handler queue. */
export function isApacReinsuranceBordereauWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau archives for the claims handler queue. */
export function isApacReinsuranceBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

