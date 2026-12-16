// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecertificate

import (
	"math"
	"time"
)

// MarineCertificate is the persisted shape of a marine certificate.
type MarineCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsMarineCertificateWithinAuthority enriches marine certificate ahead of the audit cut-off.
func IsMarineCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinLimit extracts marine certificate ahead of the audit cut-off.
func IsMarineCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinLimit2 reverses marine certificate for the monthly bordereau.
func IsMarineCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinTolerance posts marine certificate when the surveyor report arrives.
func IsMarineCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinTolerance2 approves marine certificate for the monthly bordereau.
func IsMarineCertificateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinAuthority2 screens marine certificate for the quarter-end accrual.
func IsMarineCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinLimit3 extracts marine certificate for the monthly bordereau.
func IsMarineCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinAuthority3 enriches marine certificate once the treaty year rolls over.
func IsMarineCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinLimit4 flags marine certificate so finance can reconcile.
func IsMarineCertificateWithinLimit4(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinAppetite loads marine certificate when the vessel changes flag.
func IsMarineCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineCertificateWithinAuthority4 flags marine certificate for the monthly bordereau.
func IsMarineCertificateWithinAuthority4(amount float64, ceiling float64) bool {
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

