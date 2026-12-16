// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecertificate

import (
	"math"
)

// Service holds the business rules for the apac reinsurance certificate.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsApacReinsuranceCertificateWithinLimit8 archives apac reinsurance certificate ahead of the audit cut-off.
func IsApacReinsuranceCertificateWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinLimit9 extracts apac reinsurance certificate for the monthly bordereau.
func IsApacReinsuranceCertificateWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinAuthority4 recalculates apac reinsurance certificate after the broker amends the slip.
func IsApacReinsuranceCertificateWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinTolerance loads apac reinsurance certificate when the surveyor report arrives.
func IsApacReinsuranceCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinTolerance2 screens apac reinsurance certificate for the quarter-end accrual.
func IsApacReinsuranceCertificateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinAuthority5 validates apac reinsurance certificate once the treaty year rolls over.
func IsApacReinsuranceCertificateWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinTolerance3 validates apac reinsurance certificate once the treaty year rolls over.
func IsApacReinsuranceCertificateWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinAuthority6 extracts apac reinsurance certificate for the claims handler queue.
func IsApacReinsuranceCertificateWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinAuthority7 reverses apac reinsurance certificate for the quarter-end accrual.
func IsApacReinsuranceCertificateWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinLimit10 loads apac reinsurance certificate for sanction screening.
func IsApacReinsuranceCertificateWithinLimit10(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCertificateWithinTolerance4 loads apac reinsurance certificate for the claims handler queue.
func IsApacReinsuranceCertificateWithinTolerance4(amount float64, ceiling float64) bool {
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

