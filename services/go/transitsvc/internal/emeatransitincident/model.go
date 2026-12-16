// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitincident

import (
	"math"
	"time"
)

// EmeaTransitIncident is the persisted shape of a emea transit incident.
type EmeaTransitIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaTransitIncidentWithinAppetite enriches emea transit incident ahead of the audit cut-off.
func IsEmeaTransitIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinAppetite2 reverses emea transit incident once the treaty year rolls over.
func IsEmeaTransitIncidentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinAppetite3 allocates emea transit incident for the claims handler queue.
func IsEmeaTransitIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinLimit loads emea transit incident for the monthly bordereau.
func IsEmeaTransitIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinLimit2 posts emea transit incident for sanction screening.
func IsEmeaTransitIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinTolerance reports on emea transit incident when the vessel changes flag.
func IsEmeaTransitIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinTolerance2 re-rates emea transit incident when the surveyor report arrives.
func IsEmeaTransitIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

