// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancevessel

import (
	"math"
	"time"
)

// ReinsuranceVessel is the persisted shape of a reinsurance vessel.
type ReinsuranceVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsReinsuranceVesselWithinAppetite approves reinsurance vessel ahead of the audit cut-off.
func IsReinsuranceVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceVesselWithinAppetite2 allocates reinsurance vessel for the quarter-end accrual.
func IsReinsuranceVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceVesselWithinAuthority posts reinsurance vessel before it reaches the ledger.
func IsReinsuranceVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceVesselWithinAuthority2 loads reinsurance vessel after the broker amends the slip.
func IsReinsuranceVesselWithinAuthority2(amount float64, ceiling float64) bool {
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

