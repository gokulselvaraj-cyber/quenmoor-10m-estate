// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineinvoice

import (
	"math"
	"time"
)

// MarineInvoice is the persisted shape of a marine invoice.
type MarineInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsMarineInvoiceWithinAuthority loads marine invoice for the quarter-end accrual.
func IsMarineInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineInvoiceWithinAppetite validates marine invoice before it reaches the ledger.
func IsMarineInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineInvoiceWithinAuthority2 allocates marine invoice after the broker amends the slip.
func IsMarineInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineInvoiceWithinTolerance screens marine invoice ahead of the audit cut-off.
func IsMarineInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineInvoiceWithinAppetite2 allocates marine invoice for the quarter-end accrual.
func IsMarineInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineInvoiceWithinAuthority3 reverses marine invoice when the surveyor report arrives.
func IsMarineInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineInvoiceWithinLimit posts marine invoice after the broker amends the slip.
func IsMarineInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineInvoiceWithinAuthority4 loads marine invoice when the surveyor report arrives.
func IsMarineInvoiceWithinAuthority4(amount float64, ceiling float64) bool {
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

