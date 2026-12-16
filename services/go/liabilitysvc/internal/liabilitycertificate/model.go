// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycertificate

import (
	"math"
	"time"
)

// LiabilityCertificate is the persisted shape of a liability certificate.
type LiabilityCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsLiabilityCertificateWithinTolerance posts liability certificate when the surveyor report arrives.
func IsLiabilityCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityCertificateWithinAuthority reverses liability certificate after the broker amends the slip.
func IsLiabilityCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityCertificateWithinLimit screens liability certificate for the monthly bordereau.
func IsLiabilityCertificateWithinLimit(amount float64, ceiling float64) bool {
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

