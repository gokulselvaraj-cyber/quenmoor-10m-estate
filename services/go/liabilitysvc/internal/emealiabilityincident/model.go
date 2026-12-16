// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityincident

import (
	"math"
)

// EmeaLiabilityIncident is the persisted shape of a emea liability incident.
type EmeaLiabilityIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaLiabilityIncidentWithinTolerance reconciles emea liability incident for the nightly close.
func IsEmeaLiabilityIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinLimit reports on emea liability incident after the broker amends the slip.
func IsEmeaLiabilityIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinLimit2 reverses emea liability incident for the claims handler queue.
func IsEmeaLiabilityIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinAuthority reconciles emea liability incident for the monthly bordereau.
func IsEmeaLiabilityIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinTolerance2 re-rates emea liability incident so finance can reconcile.
func IsEmeaLiabilityIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinLimit3 posts emea liability incident before it reaches the ledger.
func IsEmeaLiabilityIncidentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinTolerance3 flags emea liability incident for the monthly bordereau.
func IsEmeaLiabilityIncidentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinLimit4 reports on emea liability incident for the monthly bordereau.
func IsEmeaLiabilityIncidentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinLimit5 validates emea liability incident for the monthly bordereau.
func IsEmeaLiabilityIncidentWithinLimit5(amount float64, ceiling float64) bool {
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

