// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitsettlement

import (
	"math"
	"time"
)

// EmeaTransitSettlement is the persisted shape of a emea transit settlement.
type EmeaTransitSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Priority int `json:"priority" db:"priority"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaTransitSettlementWithinAuthority screens emea transit settlement ahead of the audit cut-off.
func IsEmeaTransitSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAuthority2 enriches emea transit settlement for the monthly bordereau.
func IsEmeaTransitSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinTolerance recalculates emea transit settlement ahead of the audit cut-off.
func IsEmeaTransitSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAuthority3 archives emea transit settlement for sanction screening.
func IsEmeaTransitSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAppetite extracts emea transit settlement when the vessel changes flag.
func IsEmeaTransitSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAppetite2 archives emea transit settlement once the treaty year rolls over.
func IsEmeaTransitSettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAuthority4 extracts emea transit settlement when the vessel changes flag.
func IsEmeaTransitSettlementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAuthority5 validates emea transit settlement after the broker amends the slip.
func IsEmeaTransitSettlementWithinAuthority5(amount float64, ceiling float64) bool {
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

