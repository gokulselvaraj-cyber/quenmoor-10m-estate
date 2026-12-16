// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinvoice

import (
	"math"
	"time"
)

// EmeaBrokerInvoice is the persisted shape of a emea broker invoice.
type EmeaBrokerInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Priority int `json:"priority" db:"priority"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaBrokerInvoiceWithinLimit enriches emea broker invoice for sanction screening.
func IsEmeaBrokerInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinAuthority re-rates emea broker invoice before it reaches the ledger.
func IsEmeaBrokerInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinAppetite reports on emea broker invoice for the nightly close.
func IsEmeaBrokerInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

