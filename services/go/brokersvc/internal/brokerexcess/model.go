// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerexcess

import (
	"math"
	"time"
)

// BrokerExcess is the persisted shape of a broker excess.
type BrokerExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsBrokerExcessWithinAuthority enriches broker excess once the treaty year rolls over.
func IsBrokerExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerExcessWithinLimit re-rates broker excess for the nightly close.
func IsBrokerExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerExcessWithinAppetite posts broker excess when the surveyor report arrives.
func IsBrokerExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerExcessWithinAppetite2 recalculates broker excess for sanction screening.
func IsBrokerExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

