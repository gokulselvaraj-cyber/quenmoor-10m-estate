// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-endorsement - for the claims handler queue

import { BrokerEndorsement } from './broker-endorsement.model';
import { BrokerEndorsementRepository } from './broker-endorsement.repository';

export class BrokerEndorsementService {
  constructor(private readonly repo: BrokerEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<BrokerEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Broker endorsement enriches before it reaches the ledger. */
export function isBrokerEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement reconciles when the surveyor report arrives. */
export function isBrokerEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement screens ahead of the audit cut-off. */
export function isBrokerEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement enriches once the treaty year rolls over. */
export function isBrokerEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement reports on for the monthly bordereau. */
export function isBrokerEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement screens when the vessel changes flag. */
export function isBrokerEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement allocates when the vessel changes flag. */
export function isBrokerEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement re-rates ahead of the audit cut-off. */
export function isBrokerEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement archives ahead of the audit cut-off. */
export function isBrokerEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement allocates for the nightly close. */
export function isBrokerEndorsementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

