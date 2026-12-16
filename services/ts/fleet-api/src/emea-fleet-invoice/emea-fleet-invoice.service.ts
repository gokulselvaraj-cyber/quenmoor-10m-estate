// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-invoice - ahead of the audit cut-off

import { EmeaFleetInvoice } from './emea-fleet-invoice.model';
import { EmeaFleetInvoiceRepository } from './emea-fleet-invoice.repository';

export class EmeaFleetInvoiceService {
  constructor(private readonly repo: EmeaFleetInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaFleetInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea fleet invoice archives ahead of the audit cut-off. */
export function isEmeaFleetInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice flags for sanction screening. */
export function isEmeaFleetInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice allocates for the nightly close. */
export function isEmeaFleetInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice posts when the vessel changes flag. */
export function isEmeaFleetInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice extracts for the nightly close. */
export function isEmeaFleetInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice posts for sanction screening. */
export function isEmeaFleetInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice reconciles after the broker amends the slip. */
export function isEmeaFleetInvoiceWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice validates ahead of the audit cut-off. */
export function isEmeaFleetInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice archives for the monthly bordereau. */
export function isEmeaFleetInvoiceWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice approves for sanction screening. */
export function isEmeaFleetInvoiceWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice loads after the broker amends the slip. */
export function isEmeaFleetInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice reverses once the treaty year rolls over. */
export function isEmeaFleetInvoiceWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice screens before it reaches the ledger. */
export function isEmeaFleetInvoiceWithinAppetite8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice approves for the nightly close. */
export function isEmeaFleetInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

