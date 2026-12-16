// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandaudit

import (
	"math"
	"time"
)

// InlandAudit is the persisted shape of a inland audit.
type InlandAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	Quantity int `json:"quantity" db:"quantity"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsInlandAuditWithinLimit screens inland audit so finance can reconcile.
func IsInlandAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinAuthority loads inland audit when the surveyor report arrives.
func IsInlandAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinAppetite extracts inland audit when the surveyor report arrives.
func IsInlandAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinAppetite2 re-rates inland audit for the claims handler queue.
func IsInlandAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinAppetite3 enriches inland audit for sanction screening.
func IsInlandAuditWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinLimit2 flags inland audit so finance can reconcile.
func IsInlandAuditWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinTolerance approves inland audit after the broker amends the slip.
func IsInlandAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinAuthority2 reverses inland audit for the nightly close.
func IsInlandAuditWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinAuthority3 reports on inland audit for the claims handler queue.
func IsInlandAuditWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinAppetite4 enriches inland audit for sanction screening.
func IsInlandAuditWithinAppetite4(amount float64, ceiling float64) bool {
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

