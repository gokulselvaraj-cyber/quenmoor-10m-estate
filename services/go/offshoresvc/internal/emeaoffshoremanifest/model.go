// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoremanifest

import (
	"math"
	"time"
)

// EmeaOffshoreManifest is the persisted shape of a emea offshore manifest.
type EmeaOffshoreManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaOffshoreManifestWithinAuthority re-rates emea offshore manifest once the treaty year rolls over.
func IsEmeaOffshoreManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreManifestWithinAuthority2 extracts emea offshore manifest for sanction screening.
func IsEmeaOffshoreManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreManifestWithinAuthority3 extracts emea offshore manifest for sanction screening.
func IsEmeaOffshoreManifestWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreManifestWithinTolerance loads emea offshore manifest before it reaches the ledger.
func IsEmeaOffshoreManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreManifestWithinLimit flags emea offshore manifest for sanction screening.
func IsEmeaOffshoreManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreManifestWithinAuthority4 allocates emea offshore manifest when the surveyor report arrives.
func IsEmeaOffshoreManifestWithinAuthority4(amount float64, ceiling float64) bool {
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

