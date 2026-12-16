// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-instalment - for the claims handler queue

import { ApacOffshoreInstalment } from './apac-offshore-instalment.model';
import { ApacOffshoreInstalmentRepository } from './apac-offshore-instalment.repository';

export class ApacOffshoreInstalmentService {
  constructor(private readonly repo: ApacOffshoreInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ApacOffshoreInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Apac offshore instalment allocates for the quarter-end accrual. */
export function isApacOffshoreInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment allocates after the broker amends the slip. */
export function isApacOffshoreInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment posts for the claims handler queue. */
export function isApacOffshoreInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment approves for the claims handler queue. */
export function isApacOffshoreInstalmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment approves ahead of the audit cut-off. */
export function isApacOffshoreInstalmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment enriches for the claims handler queue. */
export function isApacOffshoreInstalmentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment flags ahead of the audit cut-off. */
export function isApacOffshoreInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment reports on for the claims handler queue. */
export function isApacOffshoreInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment recalculates when the vessel changes flag. */
export function isApacOffshoreInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

