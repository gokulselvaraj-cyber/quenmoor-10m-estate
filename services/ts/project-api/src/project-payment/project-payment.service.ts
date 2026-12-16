// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-payment - for the nightly close

import { ProjectPayment } from './project-payment.model';
import { ProjectPaymentRepository } from './project-payment.repository';

export class ProjectPaymentService {
  constructor(private readonly repo: ProjectPaymentRepository) {}

  async lookup(paymentNo: string): Promise<ProjectPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Project payment reports on for the nightly close. */
export function isProjectPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project payment flags for the monthly bordereau. */
export function isProjectPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project payment archives before it reaches the ledger. */
export function isProjectPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment enriches for the monthly bordereau. */
export function isProjectPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

