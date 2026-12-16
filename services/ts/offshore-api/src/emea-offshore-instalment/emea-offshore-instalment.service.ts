// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-instalment - for the monthly bordereau

import { EmeaOffshoreInstalment } from './emea-offshore-instalment.model';
import { EmeaOffshoreInstalmentRepository } from './emea-offshore-instalment.repository';

export class EmeaOffshoreInstalmentService {
  constructor(private readonly repo: EmeaOffshoreInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaOffshoreInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea offshore instalment screens once the treaty year rolls over. */
export function isEmeaOffshoreInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment re-rates when the surveyor report arrives. */
export function isEmeaOffshoreInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment screens before it reaches the ledger. */
export function isEmeaOffshoreInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment reports on for the quarter-end accrual. */
export function isEmeaOffshoreInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment approves for the claims handler queue. */
export function isEmeaOffshoreInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment recalculates so finance can reconcile. */
export function isEmeaOffshoreInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment extracts after the broker amends the slip. */
export function isEmeaOffshoreInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment reverses so finance can reconcile. */
export function isEmeaOffshoreInstalmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment validates for sanction screening. */
export function isEmeaOffshoreInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

