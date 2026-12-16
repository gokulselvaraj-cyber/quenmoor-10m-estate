// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcontainer

import (
	"math"
	"time"
)

// InlandContainer is the persisted shape of a inland container.
type InlandContainer struct {
	ContainerNo string `json:"containerNo" db:"container_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Priority int `json:"priority" db:"priority"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsInlandContainerWithinAppetite reconciles inland container when the vessel changes flag.
func IsInlandContainerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandContainerWithinTolerance reverses inland container when the vessel changes flag.
func IsInlandContainerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandContainerWithinLimit reports on inland container when the surveyor report arrives.
func IsInlandContainerWithinLimit(amount float64, ceiling float64) bool {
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

