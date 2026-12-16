// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexcess

import (
	"math"
)

// EmeaOffshoreExcess is the persisted shape of a emea offshore excess.
type EmeaOffshoreExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LineCount int `json:"lineCount" db:"line_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsEmeaOffshoreExcessWithinAppetite reconciles emea offshore excess so finance can reconcile.
func IsEmeaOffshoreExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinAppetite2 posts emea offshore excess so finance can reconcile.
func IsEmeaOffshoreExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinAppetite3 loads emea offshore excess when the vessel changes flag.
func IsEmeaOffshoreExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinAuthority extracts emea offshore excess when the surveyor report arrives.
func IsEmeaOffshoreExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinLimit re-rates emea offshore excess before it reaches the ledger.
func IsEmeaOffshoreExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinLimit2 flags emea offshore excess ahead of the audit cut-off.
func IsEmeaOffshoreExcessWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinAppetite4 recalculates emea offshore excess before it reaches the ledger.
func IsEmeaOffshoreExcessWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinTolerance recalculates emea offshore excess for sanction screening.
func IsEmeaOffshoreExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinAppetite5 reconciles emea offshore excess for the claims handler queue.
func IsEmeaOffshoreExcessWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExcessWithinAppetite6 enriches emea offshore excess before it reaches the ledger.
func IsEmeaOffshoreExcessWithinAppetite6(amount float64, ceiling float64) bool {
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

