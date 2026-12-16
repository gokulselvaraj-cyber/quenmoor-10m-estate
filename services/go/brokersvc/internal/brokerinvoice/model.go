// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinvoice

import (
	"math"
	"time"
)

// BrokerInvoice is the persisted shape of a broker invoice.
type BrokerInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Priority int `json:"priority" db:"priority"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsBrokerInvoiceWithinLimit reconciles broker invoice when the surveyor report arrives.
func IsBrokerInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAuthority reconciles broker invoice for the claims handler queue.
func IsBrokerInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAuthority2 reconciles broker invoice for the quarter-end accrual.
func IsBrokerInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinTolerance reports on broker invoice when the surveyor report arrives.
func IsBrokerInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAppetite recalculates broker invoice for the claims handler queue.
func IsBrokerInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAuthority3 loads broker invoice before it reaches the ledger.
func IsBrokerInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAuthority4 validates broker invoice so finance can reconcile.
func IsBrokerInvoiceWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinLimit2 allocates broker invoice before it reaches the ledger.
func IsBrokerInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAuthority5 flags broker invoice when the vessel changes flag.
func IsBrokerInvoiceWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinAppetite2 approves broker invoice for the monthly bordereau.
func IsBrokerInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerInvoiceWithinTolerance2 archives broker invoice for sanction screening.
func IsBrokerInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

