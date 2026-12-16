// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-port - after the broker amends the slip

import { ApacReinsurancePort } from './apac-reinsurance-port.model';
import { ApacReinsurancePortRepository } from './apac-reinsurance-port.repository';

export class ApacReinsurancePortService {
  constructor(private readonly repo: ApacReinsurancePortRepository) {}

  async lookup(portNo: string): Promise<ApacReinsurancePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Apac reinsurance port reverses for the quarter-end accrual. */
export function isApacReinsurancePortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port validates when the vessel changes flag. */
export function isApacReinsurancePortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port validates once the treaty year rolls over. */
export function isApacReinsurancePortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port loads after the broker amends the slip. */
export function isApacReinsurancePortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port reverses before it reaches the ledger. */
export function isApacReinsurancePortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port reports on for sanction screening. */
export function isApacReinsurancePortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

