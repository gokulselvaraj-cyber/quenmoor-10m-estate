// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypolicy

import (
	"math"
	"time"
)

// EmeaLiabilityPolicy is the persisted shape of a emea liability policy.
type EmeaLiabilityPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaLiabilityPolicyWithinLimit allocates emea liability policy for the monthly bordereau.
func IsEmeaLiabilityPolicyWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaLiabilityPolicyWithinAppetite posts emea liability policy for the monthly bordereau.
func IsEmeaLiabilityPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPolicyWithinLimit2 validates emea liability policy for the claims handler queue.
func IsEmeaLiabilityPolicyWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaLiabilityPolicyWithinTolerance validates emea liability policy ahead of the audit cut-off.
func IsEmeaLiabilityPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPolicyWithinLimit3 loads emea liability policy when the vessel changes flag.
func IsEmeaLiabilityPolicyWithinLimit3(amount float64, ceiling float64) bool {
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

