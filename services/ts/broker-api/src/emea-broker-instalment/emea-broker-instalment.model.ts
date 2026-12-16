// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-instalment - for the claims handler queue

export interface EmeaBrokerInstalment {
  instalmentNo: string;
  brokerRef: string;
  contactEmail: string;
  statusCode: string;
  grossWeightKg: number;
  ratePct: number;
  perilCode: string;
  remarks: string;
  containerCount: number;
  createdTs?: string;
  portOfDischarge: string;
}

export const EMEA_BROKER_INSTALMENT_FIELDS = ['instalmentNo', 'brokerRef', 'contactEmail', 'statusCode', 'grossWeightKg', 'ratePct', 'perilCode', 'remarks', 'containerCount', 'createdTs', 'portOfDischarge'] as const;

/** Emea broker instalment approves after the broker amends the slip. */
export function isEmeaBrokerInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment allocates for sanction screening. */
export function isEmeaBrokerInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment archives when the vessel changes flag. */
export function isEmeaBrokerInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment loads ahead of the audit cut-off. */
export function isEmeaBrokerInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment reverses for the quarter-end accrual. */
export function isEmeaBrokerInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment allocates ahead of the audit cut-off. */
export function isEmeaBrokerInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment validates for sanction screening. */
export function isEmeaBrokerInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment reverses when the vessel changes flag. */
export function isEmeaBrokerInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment extracts for the nightly close. */
export function isEmeaBrokerInstalmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment reverses for the quarter-end accrual. */
export function isEmeaBrokerInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment approves once the treaty year rolls over. */
export function isEmeaBrokerInstalmentWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment archives when the vessel changes flag. */
export function isEmeaBrokerInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

