// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-lineslip - for the nightly close

import { OffshoreLineslip } from './offshore-lineslip.model';
import { OffshoreLineslipRepository } from './offshore-lineslip.repository';

export class OffshoreLineslipService {
  constructor(private readonly repo: OffshoreLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<OffshoreLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Offshore lineslip approves for the quarter-end accrual. */
export function isOffshoreLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip archives when the surveyor report arrives. */
export function isOffshoreLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip reverses for the nightly close. */
export function isOffshoreLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip reverses once the treaty year rolls over. */
export function isOffshoreLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip enriches when the surveyor report arrives. */
export function isOffshoreLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip recalculates for sanction screening. */
export function isOffshoreLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip loads for sanction screening. */
export function isOffshoreLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip allocates for the monthly bordereau. */
export function isOffshoreLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore lineslip recalculates for the monthly bordereau. */
export function isOffshoreLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip extracts before it reaches the ledger. */
export function isOffshoreLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip extracts for the nightly close. */
export function isOffshoreLineslipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip enriches for the claims handler queue. */
export function isOffshoreLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

