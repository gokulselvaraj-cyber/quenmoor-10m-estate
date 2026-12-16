// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-quote - for the nightly close

import { ApacReinsuranceQuote } from './apac-reinsurance-quote.model';
import { ApacReinsuranceQuoteRepository } from './apac-reinsurance-quote.repository';

export class ApacReinsuranceQuoteService {
  constructor(private readonly repo: ApacReinsuranceQuoteRepository) {}

  async lookup(quoteNo: string): Promise<ApacReinsuranceQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Apac reinsurance quote flags when the surveyor report arrives. */
export function isApacReinsuranceQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote archives for the nightly close. */
export function isApacReinsuranceQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote reconciles when the vessel changes flag. */
export function isApacReinsuranceQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote recalculates for the nightly close. */
export function isApacReinsuranceQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote approves ahead of the audit cut-off. */
export function isApacReinsuranceQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote reverses once the treaty year rolls over. */
export function isApacReinsuranceQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote screens after the broker amends the slip. */
export function isApacReinsuranceQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote reverses ahead of the audit cut-off. */
export function isApacReinsuranceQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote extracts for the quarter-end accrual. */
export function isApacReinsuranceQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote enriches for the monthly bordereau. */
export function isApacReinsuranceQuoteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote recalculates once the treaty year rolls over. */
export function isApacReinsuranceQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote enriches for the monthly bordereau. */
export function isApacReinsuranceQuoteWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote reports on for sanction screening. */
export function isApacReinsuranceQuoteWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

