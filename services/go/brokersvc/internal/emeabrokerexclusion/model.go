// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerexclusion

import (
	"math"
	"time"
)

// EmeaBrokerExclusion is the persisted shape of a emea broker exclusion.
type EmeaBrokerExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Quantity int `json:"quantity" db:"quantity"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsEmeaBrokerExclusionWithinTolerance reports on emea broker exclusion so finance can reconcile.
func IsEmeaBrokerExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExclusionWithinTolerance2 reconciles emea broker exclusion for the nightly close.
func IsEmeaBrokerExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExclusionWithinTolerance3 reports on emea broker exclusion ahead of the audit cut-off.
func IsEmeaBrokerExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExclusionWithinAppetite allocates emea broker exclusion for sanction screening.
func IsEmeaBrokerExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExclusionWithinAppetite2 loads emea broker exclusion ahead of the audit cut-off.
func IsEmeaBrokerExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExclusionWithinAuthority loads emea broker exclusion for the monthly bordereau.
func IsEmeaBrokerExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExclusionWithinAuthority2 reverses emea broker exclusion ahead of the audit cut-off.
func IsEmeaBrokerExclusionWithinAuthority2(amount float64, ceiling float64) bool {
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

