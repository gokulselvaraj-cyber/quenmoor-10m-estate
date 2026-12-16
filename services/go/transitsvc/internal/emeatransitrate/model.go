// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitrate

import (
	"math"
	"time"
)

// EmeaTransitRate is the persisted shape of a emea transit rate.
type EmeaTransitRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaTransitRateWithinLimit allocates emea transit rate once the treaty year rolls over.
func IsEmeaTransitRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRateWithinLimit2 validates emea transit rate once the treaty year rolls over.
func IsEmeaTransitRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRateWithinLimit3 recalculates emea transit rate after the broker amends the slip.
func IsEmeaTransitRateWithinLimit3(amount float64, ceiling float64) bool {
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

