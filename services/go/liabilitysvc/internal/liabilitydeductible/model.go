// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitydeductible

import (
	"math"
	"time"
)

// LiabilityDeductible is the persisted shape of a liability deductible.
type LiabilityDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsLiabilityDeductibleWithinTolerance flags liability deductible for the monthly bordereau.
func IsLiabilityDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinAuthority reports on liability deductible for the nightly close.
func IsLiabilityDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinLimit flags liability deductible ahead of the audit cut-off.
func IsLiabilityDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinLimit2 enriches liability deductible for the nightly close.
func IsLiabilityDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinLimit3 screens liability deductible once the treaty year rolls over.
func IsLiabilityDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinAppetite reconciles liability deductible for the nightly close.
func IsLiabilityDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinAuthority2 posts liability deductible so finance can reconcile.
func IsLiabilityDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinTolerance2 allocates liability deductible once the treaty year rolls over.
func IsLiabilityDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

