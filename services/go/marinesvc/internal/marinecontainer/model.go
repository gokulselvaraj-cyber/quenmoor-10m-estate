// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecontainer

import (
	"math"
)

// MarineContainer is the persisted shape of a marine container.
type MarineContainer struct {
	ContainerNo string `json:"containerNo" db:"container_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsMarineContainerWithinLimit reports on marine container when the vessel changes flag.
func IsMarineContainerWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinAuthority flags marine container when the vessel changes flag.
func IsMarineContainerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinTolerance flags marine container for the nightly close.
func IsMarineContainerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinAppetite reverses marine container for the claims handler queue.
func IsMarineContainerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinLimit2 enriches marine container for sanction screening.
func IsMarineContainerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinTolerance2 loads marine container after the broker amends the slip.
func IsMarineContainerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinAppetite2 re-rates marine container for the nightly close.
func IsMarineContainerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinLimit3 archives marine container for the claims handler queue.
func IsMarineContainerWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinTolerance3 screens marine container after the broker amends the slip.
func IsMarineContainerWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsMarineContainerWithinTolerance4 reverses marine container for the monthly bordereau.
func IsMarineContainerWithinTolerance4(amount float64, ceiling float64) bool {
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

