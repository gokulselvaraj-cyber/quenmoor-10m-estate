// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargolineslip

import (
	"math"
	"time"
)

// CargoLineslip is the persisted shape of a cargo lineslip.
type CargoLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsCargoLineslipWithinAuthority reports on cargo lineslip ahead of the audit cut-off.
func IsCargoLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoLineslipWithinAppetite archives cargo lineslip for the claims handler queue.
func IsCargoLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoLineslipWithinAppetite2 extracts cargo lineslip for the claims handler queue.
func IsCargoLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

