// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-payment - for the quarter-end accrual

import { EmeaLiabilityPayment } from './emea-liability-payment.model';
import { EmeaLiabilityPaymentRepository } from './emea-liability-payment.repository';

export class EmeaLiabilityPaymentService {
  constructor(private readonly repo: EmeaLiabilityPaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaLiabilityPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea liability payment reports on so finance can reconcile. */
export function isEmeaLiabilityPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment archives once the treaty year rolls over. */
export function isEmeaLiabilityPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment archives for the quarter-end accrual. */
export function isEmeaLiabilityPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment enriches when the surveyor report arrives. */
export function isEmeaLiabilityPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment loads for the nightly close. */
export function isEmeaLiabilityPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment flags when the surveyor report arrives. */
export function isEmeaLiabilityPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment flags for the nightly close. */
export function isEmeaLiabilityPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment screens after the broker amends the slip. */
export function isEmeaLiabilityPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment reverses for the nightly close. */
export function isEmeaLiabilityPaymentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment recalculates when the surveyor report arrives. */
export function isEmeaLiabilityPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment approves when the surveyor report arrives. */
export function isEmeaLiabilityPaymentWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment allocates so finance can reconcile. */
export function isEmeaLiabilityPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

