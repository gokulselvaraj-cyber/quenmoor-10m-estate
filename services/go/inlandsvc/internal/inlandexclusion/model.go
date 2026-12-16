// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandexclusion

import (
	"math"
)

// InlandExclusion is the persisted shape of a inland exclusion.
type InlandExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Priority int `json:"priority" db:"priority"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsInlandExclusionWithinLimit reports on inland exclusion before it reaches the ledger.
func IsInlandExclusionWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsInlandExclusionWithinAuthority flags inland exclusion for the nightly close.
func IsInlandExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandExclusionWithinAppetite extracts inland exclusion for the nightly close.
func IsInlandExclusionWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsInlandExclusionWithinAppetite2 posts inland exclusion so finance can reconcile.
func IsInlandExclusionWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsInlandExclusionWithinTolerance archives inland exclusion once the treaty year rolls over.
func IsInlandExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandExclusionWithinLimit2 reconciles inland exclusion when the surveyor report arrives.
func IsInlandExclusionWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsInlandExclusionWithinLimit3 reports on inland exclusion ahead of the audit cut-off.
func IsInlandExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandExclusionWithinLimit4 screens inland exclusion for the claims handler queue.
func IsInlandExclusionWithinLimit4(amount float64, ceiling float64) bool {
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

