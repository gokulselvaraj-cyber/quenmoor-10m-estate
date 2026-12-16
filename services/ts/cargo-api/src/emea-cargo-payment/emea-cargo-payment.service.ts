// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-payment - ahead of the audit cut-off

import { EmeaCargoPayment } from './emea-cargo-payment.model';
import { EmeaCargoPaymentRepository } from './emea-cargo-payment.repository';

export class EmeaCargoPaymentService {
  constructor(private readonly repo: EmeaCargoPaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaCargoPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea cargo payment flags for sanction screening. */
export function isEmeaCargoPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment screens ahead of the audit cut-off. */
export function isEmeaCargoPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment approves for sanction screening. */
export function isEmeaCargoPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment archives for the quarter-end accrual. */
export function isEmeaCargoPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo payment allocates for the monthly bordereau. */
export function isEmeaCargoPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo payment extracts when the vessel changes flag. */
export function isEmeaCargoPaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment reports on once the treaty year rolls over. */
export function isEmeaCargoPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment reports on so finance can reconcile. */
export function isEmeaCargoPaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo payment allocates when the vessel changes flag. */
export function isEmeaCargoPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment reconciles for the claims handler queue. */
export function isEmeaCargoPaymentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment posts ahead of the audit cut-off. */
export function isEmeaCargoPaymentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo payment screens for the claims handler queue. */
export function isEmeaCargoPaymentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

