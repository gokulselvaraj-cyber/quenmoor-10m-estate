// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-document - for the claims handler queue

import { BrokerDocument } from './broker-document.model';
import { BrokerDocumentRepository } from './broker-document.repository';

export class BrokerDocumentService {
  constructor(private readonly repo: BrokerDocumentRepository) {}

  async lookup(documentNo: string): Promise<BrokerDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Broker document flags for sanction screening. */
export function isBrokerDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker document re-rates for the nightly close. */
export function isBrokerDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document posts for the claims handler queue. */
export function isBrokerDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document enriches once the treaty year rolls over. */
export function isBrokerDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document extracts before it reaches the ledger. */
export function isBrokerDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker document re-rates when the surveyor report arrives. */
export function isBrokerDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

