// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-instalment - when the vessel changes flag

import { EmeaReinsuranceInstalment } from './emea-reinsurance-instalment.model';
import { EmeaReinsuranceInstalmentRepository } from './emea-reinsurance-instalment.repository';

export class EmeaReinsuranceInstalmentService {
  constructor(private readonly repo: EmeaReinsuranceInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaReinsuranceInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea reinsurance instalment enriches for the nightly close. */
export function isEmeaReinsuranceInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment approves before it reaches the ledger. */
export function isEmeaReinsuranceInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment screens before it reaches the ledger. */
export function isEmeaReinsuranceInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags for the monthly bordereau. */
export function isEmeaReinsuranceInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment reverses after the broker amends the slip. */
export function isEmeaReinsuranceInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment re-rates for the nightly close. */
export function isEmeaReinsuranceInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment approves for the monthly bordereau. */
export function isEmeaReinsuranceInstalmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags for sanction screening. */
export function isEmeaReinsuranceInstalmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags ahead of the audit cut-off. */
export function isEmeaReinsuranceInstalmentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags when the vessel changes flag. */
export function isEmeaReinsuranceInstalmentWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment approves for sanction screening. */
export function isEmeaReinsuranceInstalmentWithinTolerance7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

