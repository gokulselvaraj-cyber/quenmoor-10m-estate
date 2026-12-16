// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecertificate

import (
	"math"
	"time"
)

// StorageCertificate is the persisted shape of a storage certificate.
type StorageCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsStorageCertificateWithinLimit enriches storage certificate for the claims handler queue.
func IsStorageCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinLimit2 approves storage certificate for the nightly close.
func IsStorageCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinAuthority recalculates storage certificate for the monthly bordereau.
func IsStorageCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinTolerance extracts storage certificate once the treaty year rolls over.
func IsStorageCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinAuthority2 recalculates storage certificate when the vessel changes flag.
func IsStorageCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinAuthority3 approves storage certificate for the quarter-end accrual.
func IsStorageCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinLimit3 enriches storage certificate for sanction screening.
func IsStorageCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinAppetite archives storage certificate when the surveyor report arrives.
func IsStorageCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

