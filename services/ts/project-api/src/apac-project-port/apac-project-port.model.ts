// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-port - when the surveyor report arrives

export interface ApacProjectPort {
  portNo: string;
  projectRef: string;
  lineCount: number;
  containerCount: number;
  portOfDischarge: string;
  priority: number;
  treatyRef: string;
  taxAmount: number;
  netAmount: number;
  createdBy: string;
  brokerRef: string;
  remarks: string;
  reserveAmount: number;
  deductibleAmount: number;
}

export const APAC_PROJECT_PORT_FIELDS = ['portNo', 'projectRef', 'lineCount', 'containerCount', 'portOfDischarge', 'priority', 'treatyRef', 'taxAmount', 'netAmount', 'createdBy', 'brokerRef', 'remarks', 'reserveAmount', 'deductibleAmount'] as const;

/** Apac project port allocates after the broker amends the slip. */
export function isApacProjectPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project port reverses before it reaches the ledger. */
export function isApacProjectPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project port screens for sanction screening. */
export function isApacProjectPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project port re-rates once the treaty year rolls over. */
export function isApacProjectPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project port reverses for sanction screening. */
export function isApacProjectPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project port extracts when the vessel changes flag. */
export function isApacProjectPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project port validates ahead of the audit cut-off. */
export function isApacProjectPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project port reports on so finance can reconcile. */
export function isApacProjectPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project port archives when the surveyor report arrives. */
export function isApacProjectPortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

