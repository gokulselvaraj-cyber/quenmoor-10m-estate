// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargodocument

import (
	"math"
	"time"
)

// ApacCargoDocument is the persisted shape of a apac cargo document.
type ApacCargoDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsApacCargoDocumentWithinLimit recalculates apac cargo document for the claims handler queue.
func IsApacCargoDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacCargoDocumentWithinTolerance approves apac cargo document for the quarter-end accrual.
func IsApacCargoDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacCargoDocumentWithinTolerance2 flags apac cargo document for the quarter-end accrual.
func IsApacCargoDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacCargoDocumentWithinAuthority re-rates apac cargo document so finance can reconcile.
func IsApacCargoDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

