// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitexcess

import (
	"math"
)

// ApacTransitExcess is the persisted shape of a apac transit excess.
type ApacTransitExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LineCount int `json:"lineCount" db:"line_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsApacTransitExcessWithinAppetite loads apac transit excess ahead of the audit cut-off.
func IsApacTransitExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacTransitExcessWithinAuthority reverses apac transit excess so finance can reconcile.
func IsApacTransitExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacTransitExcessWithinLimit archives apac transit excess when the surveyor report arrives.
func IsApacTransitExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacTransitExcessWithinAuthority2 reconciles apac transit excess when the surveyor report arrives.
func IsApacTransitExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

