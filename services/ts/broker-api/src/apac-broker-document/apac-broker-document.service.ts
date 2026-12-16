// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-document - when the vessel changes flag

import { ApacBrokerDocument } from './apac-broker-document.model';
import { ApacBrokerDocumentRepository } from './apac-broker-document.repository';

export class ApacBrokerDocumentService {
  constructor(private readonly repo: ApacBrokerDocumentRepository) {}

  async lookup(documentNo: string): Promise<ApacBrokerDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Apac broker document flags for sanction screening. */
export function isApacBrokerDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document validates for the nightly close. */
export function isApacBrokerDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document validates when the vessel changes flag. */
export function isApacBrokerDocumentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document reconciles before it reaches the ledger. */
export function isApacBrokerDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document flags ahead of the audit cut-off. */
export function isApacBrokerDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document flags for the quarter-end accrual. */
export function isApacBrokerDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document reconciles when the surveyor report arrives. */
export function isApacBrokerDocumentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document posts when the surveyor report arrives. */
export function isApacBrokerDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

