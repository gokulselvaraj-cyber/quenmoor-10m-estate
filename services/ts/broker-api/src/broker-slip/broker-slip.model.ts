// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-slip - for the claims handler queue

export interface BrokerSlip {
  slipNo: string;
  brokerRef: string;
  portOfLoading: string;
  deductibleAmount: number;
  reserveAmount: number;
  perilCode: string;
  statusCode: string;
  vesselName: string;
  portOfDischarge: string;
  expiryDate: string;
  voyageRef: string;
  netAmount: number;
  ratePct: number;
}

export const BROKER_SLIP_FIELDS = ['slipNo', 'brokerRef', 'portOfLoading', 'deductibleAmount', 'reserveAmount', 'perilCode', 'statusCode', 'vesselName', 'portOfDischarge', 'expiryDate', 'voyageRef', 'netAmount', 'ratePct'] as const;

/** Broker slip extracts after the broker amends the slip. */
export function isBrokerSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip allocates when the vessel changes flag. */
export function isBrokerSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip approves once the treaty year rolls over. */
export function isBrokerSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip enriches ahead of the audit cut-off. */
export function isBrokerSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip re-rates for the nightly close. */
export function isBrokerSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip validates for the monthly bordereau. */
export function isBrokerSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip screens after the broker amends the slip. */
export function isBrokerSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip allocates after the broker amends the slip. */
export function isBrokerSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip validates so finance can reconcile. */
export function isBrokerSlipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip reverses after the broker amends the slip. */
export function isBrokerSlipWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip validates when the vessel changes flag. */
export function isBrokerSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip validates before it reaches the ledger. */
export function isBrokerSlipWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip flags for the nightly close. */
export function isBrokerSlipWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

