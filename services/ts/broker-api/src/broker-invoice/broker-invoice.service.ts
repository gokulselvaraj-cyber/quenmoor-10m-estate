// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-invoice - before it reaches the ledger

import { BrokerInvoice } from './broker-invoice.model';
import { BrokerInvoiceRepository } from './broker-invoice.repository';

export class BrokerInvoiceService {
  constructor(private readonly repo: BrokerInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<BrokerInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Broker invoice re-rates once the treaty year rolls over. */
export function isBrokerInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker invoice archives ahead of the audit cut-off. */
export function isBrokerInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice flags when the surveyor report arrives. */
export function isBrokerInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice approves for the nightly close. */
export function isBrokerInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker invoice re-rates for the nightly close. */
export function isBrokerInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker invoice reports on before it reaches the ledger. */
export function isBrokerInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice re-rates before it reaches the ledger. */
export function isBrokerInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice re-rates when the surveyor report arrives. */
export function isBrokerInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

