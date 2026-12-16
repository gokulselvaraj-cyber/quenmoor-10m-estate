// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcarrier

import (
	"math"
	"time"
)

// EmeaHullCarrier is the persisted shape of a emea hull carrier.
type EmeaHullCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaHullCarrierWithinAuthority approves emea hull carrier so finance can reconcile.
func IsEmeaHullCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinAuthority2 screens emea hull carrier so finance can reconcile.
func IsEmeaHullCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinTolerance reconciles emea hull carrier for sanction screening.
func IsEmeaHullCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinAppetite posts emea hull carrier for the monthly bordereau.
func IsEmeaHullCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinAuthority3 loads emea hull carrier when the vessel changes flag.
func IsEmeaHullCarrierWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinLimit screens emea hull carrier for sanction screening.
func IsEmeaHullCarrierWithinLimit(amount float64, ceiling float64) bool {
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

