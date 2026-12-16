// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-quote - once the treaty year rolls over

import { EmeaLiabilityQuote } from './emea-liability-quote.model';
import { EmeaLiabilityQuoteRepository } from './emea-liability-quote.repository';

export class EmeaLiabilityQuoteService {
  constructor(private readonly repo: EmeaLiabilityQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaLiabilityQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea liability quote extracts when the surveyor report arrives. */
export function isEmeaLiabilityQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability quote reports on once the treaty year rolls over. */
export function isEmeaLiabilityQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability quote screens after the broker amends the slip. */
export function isEmeaLiabilityQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability quote allocates before it reaches the ledger. */
export function isEmeaLiabilityQuoteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability quote approves after the broker amends the slip. */
export function isEmeaLiabilityQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote validates for the nightly close. */
export function isEmeaLiabilityQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote re-rates for the nightly close. */
export function isEmeaLiabilityQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote recalculates before it reaches the ledger. */
export function isEmeaLiabilityQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote approves for the claims handler queue. */
export function isEmeaLiabilityQuoteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability quote validates for the monthly bordereau. */
export function isEmeaLiabilityQuoteWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability quote archives for the quarter-end accrual. */
export function isEmeaLiabilityQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability quote screens when the vessel changes flag. */
export function isEmeaLiabilityQuoteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability quote archives before it reaches the ledger. */
export function isEmeaLiabilityQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote archives for the quarter-end accrual. */
export function isEmeaLiabilityQuoteWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote reverses when the surveyor report arrives. */
export function isEmeaLiabilityQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

