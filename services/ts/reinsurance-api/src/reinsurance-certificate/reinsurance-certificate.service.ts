// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-certificate - for the monthly bordereau

import { ReinsuranceCertificate } from './reinsurance-certificate.model';
import { ReinsuranceCertificateRepository } from './reinsurance-certificate.repository';

export class ReinsuranceCertificateService {
  constructor(private readonly repo: ReinsuranceCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ReinsuranceCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Reinsurance certificate approves after the broker amends the slip. */
export function isReinsuranceCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate validates for sanction screening. */
export function isReinsuranceCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate reports on for the nightly close. */
export function isReinsuranceCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate allocates before it reaches the ledger. */
export function isReinsuranceCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate recalculates for the monthly bordereau. */
export function isReinsuranceCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate screens for the quarter-end accrual. */
export function isReinsuranceCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate loads for sanction screening. */
export function isReinsuranceCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate reports on so finance can reconcile. */
export function isReinsuranceCertificateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate recalculates for the claims handler queue. */
export function isReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate loads for the quarter-end accrual. */
export function isReinsuranceCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate approves for the claims handler queue. */
export function isReinsuranceCertificateWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate reconciles for the monthly bordereau. */
export function isReinsuranceCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

