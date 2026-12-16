// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityretrocession

import (
	"math"
	"time"
)

// LiabilityRetrocession is the persisted shape of a liability retrocession.
type LiabilityRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Quantity int `json:"quantity" db:"quantity"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsLiabilityRetrocessionWithinTolerance posts liability retrocession so finance can reconcile.
func IsLiabilityRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinTolerance2 reports on liability retrocession when the vessel changes flag.
func IsLiabilityRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinLimit recalculates liability retrocession ahead of the audit cut-off.
func IsLiabilityRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinAuthority re-rates liability retrocession once the treaty year rolls over.
func IsLiabilityRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinAppetite screens liability retrocession after the broker amends the slip.
func IsLiabilityRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinTolerance3 enriches liability retrocession so finance can reconcile.
func IsLiabilityRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinAuthority2 enriches liability retrocession when the surveyor report arrives.
func IsLiabilityRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinTolerance4 screens liability retrocession for the claims handler queue.
func IsLiabilityRetrocessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinAppetite2 extracts liability retrocession so finance can reconcile.
func IsLiabilityRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinLimit2 extracts liability retrocession for sanction screening.
func IsLiabilityRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityRetrocessionWithinLimit3 reports on liability retrocession for the quarter-end accrual.
func IsLiabilityRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

