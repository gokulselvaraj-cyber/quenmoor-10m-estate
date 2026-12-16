// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-quote - ahead of the audit cut-off

import { ApacBrokerQuote } from './apac-broker-quote.model';
import { ApacBrokerQuoteRepository } from './apac-broker-quote.repository';

export class ApacBrokerQuoteService {
  constructor(private readonly repo: ApacBrokerQuoteRepository) {}

  async lookup(quoteNo: string): Promise<ApacBrokerQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Apac broker quote validates once the treaty year rolls over. */
export function isApacBrokerQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote extracts so finance can reconcile. */
export function isApacBrokerQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote screens for the monthly bordereau. */
export function isApacBrokerQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote archives for the claims handler queue. */
export function isApacBrokerQuoteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote reverses for the quarter-end accrual. */
export function isApacBrokerQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote validates ahead of the audit cut-off. */
export function isApacBrokerQuoteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker quote flags once the treaty year rolls over. */
export function isApacBrokerQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote posts for sanction screening. */
export function isApacBrokerQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote allocates when the surveyor report arrives. */
export function isApacBrokerQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker quote recalculates for the claims handler queue. */
export function isApacBrokerQuoteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker quote reverses for the claims handler queue. */
export function isApacBrokerQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker quote posts for sanction screening. */
export function isApacBrokerQuoteWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

