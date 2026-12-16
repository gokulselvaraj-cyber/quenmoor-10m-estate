// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandport

import (
	"math"
	"time"
)

// ApacInlandPort is the persisted shape of a apac inland port.
type ApacInlandPort struct {
	PortNo string `json:"portNo" db:"port_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Priority int `json:"priority" db:"priority"`
}

// IsApacInlandPortWithinAuthority loads apac inland port when the surveyor report arrives.
func IsApacInlandPortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacInlandPortWithinLimit enriches apac inland port ahead of the audit cut-off.
func IsApacInlandPortWithinLimit(amount float64, ceiling float64) bool {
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

