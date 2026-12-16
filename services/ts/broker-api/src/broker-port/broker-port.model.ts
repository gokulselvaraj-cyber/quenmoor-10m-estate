// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-port - for the claims handler queue

export interface BrokerPort {
  portNo: string;
  brokerRef: string;
  lienFlag: boolean;
  cargoClass: string;
  currencyCode: string;
  reserveAmount: number;
  treatyRef: string;
  surveyorRef: string;
  netAmount: number;
  createdTs?: string;
  portOfDischarge: string;
  quantity: number;
}

export const BROKER_PORT_FIELDS = ['portNo', 'brokerRef', 'lienFlag', 'cargoClass', 'currencyCode', 'reserveAmount', 'treatyRef', 'surveyorRef', 'netAmount', 'createdTs', 'portOfDischarge', 'quantity'] as const;

/** Broker port approves so finance can reconcile. */
export function isBrokerPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port flags once the treaty year rolls over. */
export function isBrokerPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port allocates when the vessel changes flag. */
export function isBrokerPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port reconciles for the nightly close. */
export function isBrokerPortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port reports on for the claims handler queue. */
export function isBrokerPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port posts for the claims handler queue. */
export function isBrokerPortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port recalculates so finance can reconcile. */
export function isBrokerPortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port screens for sanction screening. */
export function isBrokerPortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port flags before it reaches the ledger. */
export function isBrokerPortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port reverses ahead of the audit cut-off. */
export function isBrokerPortWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

