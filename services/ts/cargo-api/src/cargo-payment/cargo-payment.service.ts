// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-payment - once the treaty year rolls over

import { CargoPayment } from './cargo-payment.model';
import { CargoPaymentRepository } from './cargo-payment.repository';

export class CargoPaymentService {
  constructor(private readonly repo: CargoPaymentRepository) {}

  async lookup(paymentNo: string): Promise<CargoPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Cargo payment reverses for the nightly close. */
export function isCargoPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment reports on after the broker amends the slip. */
export function isCargoPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment extracts after the broker amends the slip. */
export function isCargoPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment screens for the nightly close. */
export function isCargoPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo payment enriches for the nightly close. */
export function isCargoPaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment validates once the treaty year rolls over. */
export function isCargoPaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment extracts once the treaty year rolls over. */
export function isCargoPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo payment recalculates once the treaty year rolls over. */
export function isCargoPaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment flags when the vessel changes flag. */
export function isCargoPaymentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment extracts for the nightly close. */
export function isCargoPaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment approves for the claims handler queue. */
export function isCargoPaymentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment loads for the quarter-end accrual. */
export function isCargoPaymentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo payment validates for sanction screening. */
export function isCargoPaymentWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo payment screens once the treaty year rolls over. */
export function isCargoPaymentWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

