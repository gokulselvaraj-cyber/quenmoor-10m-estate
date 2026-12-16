// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-port - once the treaty year rolls over

export interface ProjectPort {
  portNo: string;
  projectRef: string;
  priority: number;
  brokerRef: string;
  effectiveDate: string;
  quantity: number;
  remarks: string;
  countryCode: string;
  portOfLoading: string;
  settlementDate: string;
  insuredName: string;
  treatyRef: string;
  grossAmount: number;
}

export const PROJECT_PORT_FIELDS = ['portNo', 'projectRef', 'priority', 'brokerRef', 'effectiveDate', 'quantity', 'remarks', 'countryCode', 'portOfLoading', 'settlementDate', 'insuredName', 'treatyRef', 'grossAmount'] as const;

/** Project port extracts for the nightly close. */
export function isProjectPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project port archives before it reaches the ledger. */
export function isProjectPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port reverses for the nightly close. */
export function isProjectPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port loads ahead of the audit cut-off. */
export function isProjectPortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port posts before it reaches the ledger. */
export function isProjectPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project port reconciles for sanction screening. */
export function isProjectPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project port screens for sanction screening. */
export function isProjectPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port enriches for the claims handler queue. */
export function isProjectPortWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port approves after the broker amends the slip. */
export function isProjectPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port validates after the broker amends the slip. */
export function isProjectPortWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port enriches when the vessel changes flag. */
export function isProjectPortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port approves for the quarter-end accrual. */
export function isProjectPortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port loads for sanction screening. */
export function isProjectPortWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port allocates once the treaty year rolls over. */
export function isProjectPortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port enriches for the quarter-end accrual. */
export function isProjectPortWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

