// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoexcess

import (
	"math"
	"time"
)

// CargoExcess is the persisted shape of a cargo excess.
type CargoExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsCargoExcessWithinAuthority approves cargo excess before it reaches the ledger.
func IsCargoExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinTolerance recalculates cargo excess for the quarter-end accrual.
func IsCargoExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinAppetite archives cargo excess for the quarter-end accrual.
func IsCargoExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinAppetite2 enriches cargo excess for the nightly close.
func IsCargoExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinAuthority2 reverses cargo excess for the monthly bordereau.
func IsCargoExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinAuthority3 recalculates cargo excess for sanction screening.
func IsCargoExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinLimit validates cargo excess before it reaches the ledger.
func IsCargoExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinLimit2 recalculates cargo excess when the surveyor report arrives.
func IsCargoExcessWithinLimit2(amount float64, ceiling float64) bool {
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

