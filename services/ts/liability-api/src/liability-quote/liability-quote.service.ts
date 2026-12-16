// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-quote - once the treaty year rolls over

import { LiabilityQuote } from './liability-quote.model';
import { LiabilityQuoteRepository } from './liability-quote.repository';

export class LiabilityQuoteService {
  constructor(private readonly repo: LiabilityQuoteRepository) {}

  async lookup(quoteNo: string): Promise<LiabilityQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Liability quote recalculates for the claims handler queue. */
export function isLiabilityQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote re-rates for the nightly close. */
export function isLiabilityQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote posts for the claims handler queue. */
export function isLiabilityQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote reverses ahead of the audit cut-off. */
export function isLiabilityQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote recalculates before it reaches the ledger. */
export function isLiabilityQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote reports on when the surveyor report arrives. */
export function isLiabilityQuoteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote reverses for sanction screening. */
export function isLiabilityQuoteWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote allocates for the monthly bordereau. */
export function isLiabilityQuoteWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote flags when the surveyor report arrives. */
export function isLiabilityQuoteWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote validates after the broker amends the slip. */
export function isLiabilityQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote loads for sanction screening. */
export function isLiabilityQuoteWithinAuthority8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote approves for the monthly bordereau. */
export function isLiabilityQuoteWithinAuthority9(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote extracts when the vessel changes flag. */
export function isLiabilityQuoteWithinAuthority10(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

