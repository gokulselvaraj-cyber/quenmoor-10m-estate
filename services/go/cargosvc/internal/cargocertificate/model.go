// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocertificate

import (
	"math"
	"time"
)

// CargoCertificate is the persisted shape of a cargo certificate.
type CargoCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Priority int `json:"priority" db:"priority"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsCargoCertificateWithinTolerance approves cargo certificate before it reaches the ledger.
func IsCargoCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoCertificateWithinAuthority validates cargo certificate before it reaches the ledger.
func IsCargoCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoCertificateWithinAuthority2 archives cargo certificate ahead of the audit cut-off.
func IsCargoCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoCertificateWithinAppetite flags cargo certificate once the treaty year rolls over.
func IsCargoCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

