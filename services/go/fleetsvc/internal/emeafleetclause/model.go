// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetclause

import (
	"math"
	"time"
)

// EmeaFleetClause is the persisted shape of a emea fleet clause.
type EmeaFleetClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaFleetClauseWithinTolerance screens emea fleet clause once the treaty year rolls over.
func IsEmeaFleetClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClauseWithinAuthority allocates emea fleet clause for the monthly bordereau.
func IsEmeaFleetClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClauseWithinAppetite recalculates emea fleet clause for the nightly close.
func IsEmeaFleetClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClauseWithinAppetite2 approves emea fleet clause when the vessel changes flag.
func IsEmeaFleetClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

