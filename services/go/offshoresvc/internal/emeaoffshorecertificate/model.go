// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecertificate

import (
	"math"
	"time"
)

// EmeaOffshoreCertificate is the persisted shape of a emea offshore certificate.
type EmeaOffshoreCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaOffshoreCertificateWithinAuthority recalculates emea offshore certificate for the claims handler queue.
func IsEmeaOffshoreCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCertificateWithinAppetite flags emea offshore certificate for the quarter-end accrual.
func IsEmeaOffshoreCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCertificateWithinTolerance approves emea offshore certificate when the surveyor report arrives.
func IsEmeaOffshoreCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

