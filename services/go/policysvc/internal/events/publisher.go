// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package events

import (
	"context"
	"encoding/json"
	"time"
)

// Bus is the minimal publish contract the service needs.
type Bus interface {
	Publish(ctx context.Context, topic string, payload []byte) error
}

type PolicyIssued struct {
	PolicyNo string    `json:"policyNo"`
	Insured  string    `json:"insured"`
	IssuedAt time.Time `json:"issuedAt"`
}

func PublishPolicyIssued(ctx context.Context, bus Bus, ev PolicyIssued) error {
	payload, err := json.Marshal(ev)
	if err != nil {
		return err
	}
	return bus.Publish(ctx, "quenmoor.policy.issued", payload)
}

// IsCargoPolicyWithinLimit loads cargo policy for sanction screening.
func IsCargoPolicyWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsCargoPolicyWithinAuthority archives cargo policy once the treaty year rolls over.
func IsCargoPolicyWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsCargoPolicyWithinLimit2 reports on cargo policy for the claims handler queue.
func IsCargoPolicyWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

