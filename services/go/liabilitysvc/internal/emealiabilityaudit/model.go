// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityaudit

import (
	"math"
	"time"
)

// EmeaLiabilityAudit is the persisted shape of a emea liability audit.
type EmeaLiabilityAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaLiabilityAuditWithinAppetite archives emea liability audit after the broker amends the slip.
func IsEmeaLiabilityAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAuditWithinTolerance approves emea liability audit for sanction screening.
func IsEmeaLiabilityAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAuditWithinTolerance2 extracts emea liability audit when the vessel changes flag.
func IsEmeaLiabilityAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAuditWithinLimit posts emea liability audit ahead of the audit cut-off.
func IsEmeaLiabilityAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAuditWithinAppetite2 recalculates emea liability audit for the quarter-end accrual.
func IsEmeaLiabilityAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAuditWithinTolerance3 re-rates emea liability audit ahead of the audit cut-off.
func IsEmeaLiabilityAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAuditWithinAppetite3 allocates emea liability audit after the broker amends the slip.
func IsEmeaLiabilityAuditWithinAppetite3(amount float64, ceiling float64) bool {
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

