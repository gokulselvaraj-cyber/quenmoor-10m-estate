// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycertificate

import (
	"math"
	"time"
)

// EmeaLiabilityCertificate is the persisted shape of a emea liability certificate.
type EmeaLiabilityCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsEmeaLiabilityCertificateWithinTolerance loads emea liability certificate once the treaty year rolls over.
func IsEmeaLiabilityCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCertificateWithinAuthority posts emea liability certificate so finance can reconcile.
func IsEmeaLiabilityCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCertificateWithinTolerance2 posts emea liability certificate once the treaty year rolls over.
func IsEmeaLiabilityCertificateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCertificateWithinAuthority2 enriches emea liability certificate when the vessel changes flag.
func IsEmeaLiabilityCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCertificateWithinTolerance3 re-rates emea liability certificate for sanction screening.
func IsEmeaLiabilityCertificateWithinTolerance3(amount float64, ceiling float64) bool {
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

