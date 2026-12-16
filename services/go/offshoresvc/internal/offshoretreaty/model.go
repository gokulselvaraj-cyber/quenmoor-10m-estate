// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoretreaty

import (
	"math"
	"time"
)

// OffshoreTreaty is the persisted shape of a offshore treaty.
type OffshoreTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Quantity int `json:"quantity" db:"quantity"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsOffshoreTreatyWithinLimit archives offshore treaty once the treaty year rolls over.
func IsOffshoreTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreTreatyWithinLimit2 loads offshore treaty ahead of the audit cut-off.
func IsOffshoreTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreTreatyWithinAppetite posts offshore treaty when the surveyor report arrives.
func IsOffshoreTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreTreatyWithinTolerance screens offshore treaty when the surveyor report arrives.
func IsOffshoreTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

