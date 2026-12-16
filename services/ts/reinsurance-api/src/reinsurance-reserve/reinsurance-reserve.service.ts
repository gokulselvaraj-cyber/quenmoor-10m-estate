// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-reserve - for the monthly bordereau

import { ReinsuranceReserve } from './reinsurance-reserve.model';
import { ReinsuranceReserveRepository } from './reinsurance-reserve.repository';

export class ReinsuranceReserveService {
  constructor(private readonly repo: ReinsuranceReserveRepository) {}

  async lookup(reserveNo: string): Promise<ReinsuranceReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Reinsurance reserve extracts for sanction screening. */
export function isReinsuranceReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve screens for the quarter-end accrual. */
export function isReinsuranceReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve archives for the monthly bordereau. */
export function isReinsuranceReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve extracts for the quarter-end accrual. */
export function isReinsuranceReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve approves when the surveyor report arrives. */
export function isReinsuranceReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve approves for the claims handler queue. */
export function isReinsuranceReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve flags when the surveyor report arrives. */
export function isReinsuranceReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve posts ahead of the audit cut-off. */
export function isReinsuranceReserveWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve approves when the surveyor report arrives. */
export function isReinsuranceReserveWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

