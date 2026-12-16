// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceinvoice

import (
	"math"
)

// ReinsuranceInvoice is the persisted shape of a reinsurance invoice.
type ReinsuranceInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsReinsuranceInvoiceWithinAppetite validates reinsurance invoice after the broker amends the slip.
func IsReinsuranceInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceInvoiceWithinAppetite2 reports on reinsurance invoice before it reaches the ledger.
func IsReinsuranceInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceInvoiceWithinLimit extracts reinsurance invoice for the quarter-end accrual.
func IsReinsuranceInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceInvoiceWithinAppetite3 posts reinsurance invoice for the claims handler queue.
func IsReinsuranceInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceInvoiceWithinLimit2 reconciles reinsurance invoice when the vessel changes flag.
func IsReinsuranceInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

