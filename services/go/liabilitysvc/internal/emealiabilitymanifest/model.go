// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitymanifest

import (
	"math"
	"time"
)

// EmeaLiabilityManifest is the persisted shape of a emea liability manifest.
type EmeaLiabilityManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Quantity int `json:"quantity" db:"quantity"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaLiabilityManifestWithinTolerance posts emea liability manifest for the nightly close.
func IsEmeaLiabilityManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinAppetite validates emea liability manifest once the treaty year rolls over.
func IsEmeaLiabilityManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinTolerance2 archives emea liability manifest after the broker amends the slip.
func IsEmeaLiabilityManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinTolerance3 allocates emea liability manifest for the nightly close.
func IsEmeaLiabilityManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinLimit recalculates emea liability manifest once the treaty year rolls over.
func IsEmeaLiabilityManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinLimit2 validates emea liability manifest once the treaty year rolls over.
func IsEmeaLiabilityManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinAuthority posts emea liability manifest when the surveyor report arrives.
func IsEmeaLiabilityManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinLimit3 archives emea liability manifest ahead of the audit cut-off.
func IsEmeaLiabilityManifestWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinAuthority2 reports on emea liability manifest before it reaches the ledger.
func IsEmeaLiabilityManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityManifestWithinTolerance4 re-rates emea liability manifest for sanction screening.
func IsEmeaLiabilityManifestWithinTolerance4(amount float64, ceiling float64) bool {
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

