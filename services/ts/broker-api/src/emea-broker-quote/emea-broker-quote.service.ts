// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-quote - after the broker amends the slip

import { EmeaBrokerQuote } from './emea-broker-quote.model';
import { EmeaBrokerQuoteRepository } from './emea-broker-quote.repository';

export class EmeaBrokerQuoteService {
  constructor(private readonly repo: EmeaBrokerQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaBrokerQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea broker quote enriches for the claims handler queue. */
export function isEmeaBrokerQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote archives so finance can reconcile. */
export function isEmeaBrokerQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote archives for the nightly close. */
export function isEmeaBrokerQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote enriches after the broker amends the slip. */
export function isEmeaBrokerQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote loads for the monthly bordereau. */
export function isEmeaBrokerQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote reports on for the quarter-end accrual. */
export function isEmeaBrokerQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote recalculates for the claims handler queue. */
export function isEmeaBrokerQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote posts so finance can reconcile. */
export function isEmeaBrokerQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote re-rates once the treaty year rolls over. */
export function isEmeaBrokerQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote approves for the monthly bordereau. */
export function isEmeaBrokerQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote loads for the monthly bordereau. */
export function isEmeaBrokerQuoteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote archives so finance can reconcile. */
export function isEmeaBrokerQuoteWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote extracts when the surveyor report arrives. */
export function isEmeaBrokerQuoteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote extracts for the claims handler queue. */
export function isEmeaBrokerQuoteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote enriches once the treaty year rolls over. */
export function isEmeaBrokerQuoteWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

