// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitdepot

import (
	"math"
	"time"
)

// EmeaTransitDepot is the persisted shape of a emea transit depot.
type EmeaTransitDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Quantity int `json:"quantity" db:"quantity"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaTransitDepotWithinLimit reconciles emea transit depot once the treaty year rolls over.
func IsEmeaTransitDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinAuthority re-rates emea transit depot when the vessel changes flag.
func IsEmeaTransitDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinAuthority2 archives emea transit depot after the broker amends the slip.
func IsEmeaTransitDepotWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinTolerance posts emea transit depot for the nightly close.
func IsEmeaTransitDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinTolerance2 posts emea transit depot for the monthly bordereau.
func IsEmeaTransitDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinAppetite extracts emea transit depot when the surveyor report arrives.
func IsEmeaTransitDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinAppetite2 reverses emea transit depot when the vessel changes flag.
func IsEmeaTransitDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinAuthority3 re-rates emea transit depot for the monthly bordereau.
func IsEmeaTransitDepotWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitDepotWithinTolerance3 reconciles emea transit depot for the monthly bordereau.
func IsEmeaTransitDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinAuthority4 flags emea transit depot when the surveyor report arrives.
func IsEmeaTransitDepotWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinTolerance4 reverses emea transit depot ahead of the audit cut-off.
func IsEmeaTransitDepotWithinTolerance4(amount float64, ceiling float64) bool {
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

