// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-bordereau - for sanction screening

export interface BrokerBordereau {
  bordereauNo: string;
  brokerRef: string;
  reserveAmount: number;
  surveyorRef: string;
  deductibleAmount: number;
  effectiveDate: string;
  insuredName: string;
  portOfDischarge: string;
  treatyRef: string;
  priority: number;
}

export const BROKER_BORDEREAU_FIELDS = ['bordereauNo', 'brokerRef', 'reserveAmount', 'surveyorRef', 'deductibleAmount', 'effectiveDate', 'insuredName', 'portOfDischarge', 'treatyRef', 'priority'] as const;

/** Broker bordereau loads for the claims handler queue. */
export function isBrokerBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker bordereau reconciles when the surveyor report arrives. */
export function isBrokerBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker bordereau approves before it reaches the ledger. */
export function isBrokerBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau flags before it reaches the ledger. */
export function isBrokerBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau recalculates for the claims handler queue. */
export function isBrokerBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau enriches when the vessel changes flag. */
export function isBrokerBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker bordereau posts after the broker amends the slip. */
export function isBrokerBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker bordereau reconciles when the vessel changes flag. */
export function isBrokerBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker bordereau reverses after the broker amends the slip. */
export function isBrokerBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker bordereau re-rates so finance can reconcile. */
export function isBrokerBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau posts when the vessel changes flag. */
export function isBrokerBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker bordereau re-rates for the claims handler queue. */
export function isBrokerBordereauWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

