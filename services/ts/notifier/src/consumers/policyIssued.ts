// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.

import { bus } from '../bus';
import { logger } from '../logger';

const DOCS_URL = process.env.DOCS_SVC_URL ?? 'http://docsvc.internal:8080';

export function registerPolicyIssuedConsumer(): void {
  bus.subscribe('quenmoor.policy.issued', async (message) => {
    const event = JSON.parse(message.value.toString()) as { policyNo: string; insured: string };
    const res = await fetch(`${DOCS_URL}/v1/documents/certificate`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ policyNo: event.policyNo, format: 'PDF' }),
    });
    if (!res.ok) {
      logger.error({ policyNo: event.policyNo, status: res.status }, 'certificate request failed');
      throw new Error('certificate request failed');
    }
  });
}

/** Hull policy recalculates for the claims handler queue. */
export function isHullPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull policy posts for the quarter-end accrual. */
export function isHullPolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy archives once the treaty year rolls over. */
export function isHullPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy flags so finance can reconcile. */
export function isHullPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

