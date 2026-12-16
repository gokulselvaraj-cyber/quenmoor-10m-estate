// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceaccumulation

import (
	"math"
	"time"
)

// ReinsuranceAccumulation is the persisted shape of a reinsurance accumulation.
type ReinsuranceAccumulation struct {
	AccumulationNo string `json:"accumulationNo" db:"accumulation_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsReinsuranceAccumulationWithinTolerance loads reinsurance accumulation for the quarter-end accrual.
func IsReinsuranceAccumulationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceAccumulationWithinLimit validates reinsurance accumulation so finance can reconcile.
func IsReinsuranceAccumulationWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceAccumulationWithinAppetite approves reinsurance accumulation before it reaches the ledger.
func IsReinsuranceAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceAccumulationWithinLimit2 extracts reinsurance accumulation when the vessel changes flag.
func IsReinsuranceAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceAccumulationWithinAppetite2 extracts reinsurance accumulation once the treaty year rolls over.
func IsReinsuranceAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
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

