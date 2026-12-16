// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinvoice

import (
	"math"
	"time"
)

// EmeaMarineInvoice is the persisted shape of a emea marine invoice.
type EmeaMarineInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaMarineInvoiceWithinAuthority archives emea marine invoice for the claims handler queue.
func IsEmeaMarineInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinTolerance re-rates emea marine invoice after the broker amends the slip.
func IsEmeaMarineInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinAuthority2 validates emea marine invoice ahead of the audit cut-off.
func IsEmeaMarineInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInvoiceWithinAppetite archives emea marine invoice ahead of the audit cut-off.
func IsEmeaMarineInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

