// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-port - for the quarter-end accrual

import { EmeaBrokerPort } from './emea-broker-port.model';
import { EmeaBrokerPortRepository } from './emea-broker-port.repository';

export class EmeaBrokerPortService {
  constructor(private readonly repo: EmeaBrokerPortRepository) {}

  async lookup(portNo: string): Promise<EmeaBrokerPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea broker port loads for the nightly close. */
export function isEmeaBrokerPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker port re-rates so finance can reconcile. */
export function isEmeaBrokerPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker port loads for sanction screening. */
export function isEmeaBrokerPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port reports on for the quarter-end accrual. */
export function isEmeaBrokerPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

