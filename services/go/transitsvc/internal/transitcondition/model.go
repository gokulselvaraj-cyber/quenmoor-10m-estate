// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcondition

import (
	"math"
	"time"
)

// TransitCondition is the persisted shape of a transit condition.
type TransitCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Priority int `json:"priority" db:"priority"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsTransitConditionWithinAuthority loads transit condition when the vessel changes flag.
func IsTransitConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitConditionWithinLimit approves transit condition when the vessel changes flag.
func IsTransitConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitConditionWithinLimit2 archives transit condition once the treaty year rolls over.
func IsTransitConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitConditionWithinAuthority2 reverses transit condition for the quarter-end accrual.
func IsTransitConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

