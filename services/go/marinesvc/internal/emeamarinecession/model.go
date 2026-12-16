// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecession

import (
	"math"
	"time"
)

// EmeaMarineCession is the persisted shape of a emea marine cession.
type EmeaMarineCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Remarks string `json:"remarks" db:"remarks"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsEmeaMarineCessionWithinLimit archives emea marine cession when the vessel changes flag.
func IsEmeaMarineCessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinAppetite approves emea marine cession after the broker amends the slip.
func IsEmeaMarineCessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinLimit2 screens emea marine cession after the broker amends the slip.
func IsEmeaMarineCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinAppetite2 re-rates emea marine cession for the nightly close.
func IsEmeaMarineCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinAuthority extracts emea marine cession for sanction screening.
func IsEmeaMarineCessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinAuthority2 reverses emea marine cession when the vessel changes flag.
func IsEmeaMarineCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinAppetite3 posts emea marine cession once the treaty year rolls over.
func IsEmeaMarineCessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinAppetite4 flags emea marine cession ahead of the audit cut-off.
func IsEmeaMarineCessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinLimit3 enriches emea marine cession for the claims handler queue.
func IsEmeaMarineCessionWithinLimit3(amount float64, ceiling float64) bool {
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

