// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreclaim

import (
	"math"
	"time"
)

// EmeaOffshoreClaim is the persisted shape of a emea offshore claim.
type EmeaOffshoreClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaOffshoreClaimWithinTolerance flags emea offshore claim for the monthly bordereau.
func IsEmeaOffshoreClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreClaimWithinAppetite extracts emea offshore claim once the treaty year rolls over.
func IsEmeaOffshoreClaimWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreClaimWithinLimit flags emea offshore claim before it reaches the ledger.
func IsEmeaOffshoreClaimWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreClaimWithinAppetite2 enriches emea offshore claim so finance can reconcile.
func IsEmeaOffshoreClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreClaimWithinAppetite3 validates emea offshore claim once the treaty year rolls over.
func IsEmeaOffshoreClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

