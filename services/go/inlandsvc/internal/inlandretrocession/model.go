// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandretrocession

import (
	"math"
	"time"
)

// InlandRetrocession is the persisted shape of a inland retrocession.
type InlandRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsInlandRetrocessionWithinAuthority re-rates inland retrocession once the treaty year rolls over.
func IsInlandRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandRetrocessionWithinAppetite validates inland retrocession when the vessel changes flag.
func IsInlandRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandRetrocessionWithinAppetite2 loads inland retrocession so finance can reconcile.
func IsInlandRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandRetrocessionWithinAppetite3 flags inland retrocession before it reaches the ledger.
func IsInlandRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandRetrocessionWithinAppetite4 validates inland retrocession so finance can reconcile.
func IsInlandRetrocessionWithinAppetite4(amount float64, ceiling float64) bool {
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

