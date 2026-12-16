// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreaudit

import (
	"math"
)

// OffshoreAudit is the persisted shape of a offshore audit.
type OffshoreAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Priority int `json:"priority" db:"priority"`
	Quantity int `json:"quantity" db:"quantity"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsOffshoreAuditWithinTolerance validates offshore audit for sanction screening.
func IsOffshoreAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreAuditWithinTolerance2 allocates offshore audit ahead of the audit cut-off.
func IsOffshoreAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreAuditWithinTolerance3 posts offshore audit after the broker amends the slip.
func IsOffshoreAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreAuditWithinTolerance4 reports on offshore audit before it reaches the ledger.
func IsOffshoreAuditWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsOffshoreAuditWithinLimit flags offshore audit once the treaty year rolls over.
func IsOffshoreAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreAuditWithinLimit2 re-rates offshore audit once the treaty year rolls over.
func IsOffshoreAuditWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreAuditWithinTolerance5 posts offshore audit before it reaches the ledger.
func IsOffshoreAuditWithinTolerance5(amount float64, ceiling float64) bool {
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

