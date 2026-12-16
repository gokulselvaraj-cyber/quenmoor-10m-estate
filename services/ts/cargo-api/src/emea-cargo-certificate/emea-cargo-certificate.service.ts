// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-certificate - for the nightly close

import { EmeaCargoCertificate } from './emea-cargo-certificate.model';
import { EmeaCargoCertificateRepository } from './emea-cargo-certificate.repository';

export class EmeaCargoCertificateService {
  constructor(private readonly repo: EmeaCargoCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaCargoCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea cargo certificate approves for sanction screening. */
export function isEmeaCargoCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate reconciles for the claims handler queue. */
export function isEmeaCargoCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate validates for the claims handler queue. */
export function isEmeaCargoCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate reconciles once the treaty year rolls over. */
export function isEmeaCargoCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate screens ahead of the audit cut-off. */
export function isEmeaCargoCertificateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate reconciles for the monthly bordereau. */
export function isEmeaCargoCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate loads for the quarter-end accrual. */
export function isEmeaCargoCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate allocates once the treaty year rolls over. */
export function isEmeaCargoCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate screens for the nightly close. */
export function isEmeaCargoCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate reports on for the nightly close. */
export function isEmeaCargoCertificateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate validates for sanction screening. */
export function isEmeaCargoCertificateWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo certificate recalculates for sanction screening. */
export function isEmeaCargoCertificateWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

