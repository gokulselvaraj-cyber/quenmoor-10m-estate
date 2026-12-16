// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitpolicy

import (
	"math"
	"time"
)

// EmeaTransitPolicy is the persisted shape of a emea transit policy.
type EmeaTransitPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaTransitPolicyWithinAppetite posts emea transit policy when the surveyor report arrives.
func IsEmeaTransitPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPolicyWithinAuthority flags emea transit policy once the treaty year rolls over.
func IsEmeaTransitPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPolicyWithinAuthority2 reports on emea transit policy for the nightly close.
func IsEmeaTransitPolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPolicyWithinAuthority3 loads emea transit policy when the vessel changes flag.
func IsEmeaTransitPolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPolicyWithinAuthority4 flags emea transit policy when the surveyor report arrives.
func IsEmeaTransitPolicyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPolicyWithinAuthority5 posts emea transit policy before it reaches the ledger.
func IsEmeaTransitPolicyWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPolicyWithinAuthority6 posts emea transit policy for sanction screening.
func IsEmeaTransitPolicyWithinAuthority6(amount float64, ceiling float64) bool {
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

