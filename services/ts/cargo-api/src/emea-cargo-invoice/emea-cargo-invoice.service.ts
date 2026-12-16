// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-invoice - for the nightly close

import { EmeaCargoInvoice } from './emea-cargo-invoice.model';
import { EmeaCargoInvoiceRepository } from './emea-cargo-invoice.repository';

export class EmeaCargoInvoiceService {
  constructor(private readonly repo: EmeaCargoInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaCargoInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea cargo invoice validates so finance can reconcile. */
export function isEmeaCargoInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice validates before it reaches the ledger. */
export function isEmeaCargoInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice re-rates so finance can reconcile. */
export function isEmeaCargoInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice extracts so finance can reconcile. */
export function isEmeaCargoInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice archives once the treaty year rolls over. */
export function isEmeaCargoInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice reports on ahead of the audit cut-off. */
export function isEmeaCargoInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice flags when the surveyor report arrives. */
export function isEmeaCargoInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice enriches once the treaty year rolls over. */
export function isEmeaCargoInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice recalculates for the monthly bordereau. */
export function isEmeaCargoInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice flags before it reaches the ledger. */
export function isEmeaCargoInvoiceWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice posts for the claims handler queue. */
export function isEmeaCargoInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice posts ahead of the audit cut-off. */
export function isEmeaCargoInvoiceWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice posts when the vessel changes flag. */
export function isEmeaCargoInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

