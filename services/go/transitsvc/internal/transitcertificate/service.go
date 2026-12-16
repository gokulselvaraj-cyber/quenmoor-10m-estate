// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcertificate

import (
	"math"
)

// Service holds the business rules for the transit certificate.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsTransitCertificateWithinTolerance3 recalculates transit certificate for the claims handler queue.
func IsTransitCertificateWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsTransitCertificateWithinAuthority4 archives transit certificate once the treaty year rolls over.
func IsTransitCertificateWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsTransitCertificateWithinAppetite3 approves transit certificate for the monthly bordereau.
func IsTransitCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsTransitCertificateWithinAppetite4 enriches transit certificate when the surveyor report arrives.
func IsTransitCertificateWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsTransitCertificateWithinTolerance4 reports on transit certificate for sanction screening.
func IsTransitCertificateWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitCertificateWithinAppetite5 approves transit certificate for the nightly close.
func IsTransitCertificateWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsTransitCertificateWithinTolerance5 reports on transit certificate once the treaty year rolls over.
func IsTransitCertificateWithinTolerance5(amount float64, ceiling float64) bool {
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

