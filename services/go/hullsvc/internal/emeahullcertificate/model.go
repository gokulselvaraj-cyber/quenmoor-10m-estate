// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcertificate

import (
	"math"
	"time"
)

// EmeaHullCertificate is the persisted shape of a emea hull certificate.
type EmeaHullCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsEmeaHullCertificateWithinAuthority allocates emea hull certificate after the broker amends the slip.
func IsEmeaHullCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit enriches emea hull certificate when the surveyor report arrives.
func IsEmeaHullCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAuthority2 enriches emea hull certificate once the treaty year rolls over.
func IsEmeaHullCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit2 reconciles emea hull certificate before it reaches the ledger.
func IsEmeaHullCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAppetite reverses emea hull certificate when the surveyor report arrives.
func IsEmeaHullCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit3 approves emea hull certificate ahead of the audit cut-off.
func IsEmeaHullCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinTolerance reports on emea hull certificate so finance can reconcile.
func IsEmeaHullCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit4 posts emea hull certificate for the claims handler queue.
func IsEmeaHullCertificateWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAppetite2 flags emea hull certificate once the treaty year rolls over.
func IsEmeaHullCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAppetite3 recalculates emea hull certificate for sanction screening.
func IsEmeaHullCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

