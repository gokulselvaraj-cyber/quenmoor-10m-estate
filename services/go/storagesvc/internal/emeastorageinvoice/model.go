// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinvoice

import (
	"math"
	"time"
)

// EmeaStorageInvoice is the persisted shape of a emea storage invoice.
type EmeaStorageInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsEmeaStorageInvoiceWithinTolerance posts emea storage invoice for the monthly bordereau.
func IsEmeaStorageInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinTolerance2 reports on emea storage invoice before it reaches the ledger.
func IsEmeaStorageInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinAuthority reverses emea storage invoice so finance can reconcile.
func IsEmeaStorageInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinAuthority2 flags emea storage invoice for the claims handler queue.
func IsEmeaStorageInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinAppetite loads emea storage invoice for the claims handler queue.
func IsEmeaStorageInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

