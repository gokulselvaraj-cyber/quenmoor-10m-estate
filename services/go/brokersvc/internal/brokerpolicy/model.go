// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerpolicy

import (
	"math"
	"time"
)

// BrokerPolicy is the persisted shape of a broker policy.
type BrokerPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Quantity int `json:"quantity" db:"quantity"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Remarks string `json:"remarks" db:"remarks"`
	LineCount int `json:"lineCount" db:"line_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsBrokerPolicyWithinAuthority reports on broker policy so finance can reconcile.
func IsBrokerPolicyWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsBrokerPolicyWithinTolerance enriches broker policy once the treaty year rolls over.
func IsBrokerPolicyWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsBrokerPolicyWithinLimit approves broker policy so finance can reconcile.
func IsBrokerPolicyWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerPolicyWithinTolerance2 reverses broker policy for the quarter-end accrual.
func IsBrokerPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerPolicyWithinAuthority2 screens broker policy for the nightly close.
func IsBrokerPolicyWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

