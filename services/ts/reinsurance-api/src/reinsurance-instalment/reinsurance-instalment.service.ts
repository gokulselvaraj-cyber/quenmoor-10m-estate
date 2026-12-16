// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-instalment - for the monthly bordereau

import { ReinsuranceInstalment } from './reinsurance-instalment.model';
import { ReinsuranceInstalmentRepository } from './reinsurance-instalment.repository';

export class ReinsuranceInstalmentService {
  constructor(private readonly repo: ReinsuranceInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ReinsuranceInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Reinsurance instalment screens before it reaches the ledger. */
export function isReinsuranceInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment flags when the surveyor report arrives. */
export function isReinsuranceInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment loads for the nightly close. */
export function isReinsuranceInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment re-rates when the surveyor report arrives. */
export function isReinsuranceInstalmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment flags after the broker amends the slip. */
export function isReinsuranceInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance instalment enriches before it reaches the ledger. */
export function isReinsuranceInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

