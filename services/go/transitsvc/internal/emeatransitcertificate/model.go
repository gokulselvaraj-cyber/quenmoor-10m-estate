// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcertificate

import (
	"math"
	"time"
)

// EmeaTransitCertificate is the persisted shape of a emea transit certificate.
type EmeaTransitCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsEmeaTransitCertificateWithinLimit allocates emea transit certificate when the surveyor report arrives.
func IsEmeaTransitCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCertificateWithinAppetite reconciles emea transit certificate when the vessel changes flag.
func IsEmeaTransitCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCertificateWithinAppetite2 reconciles emea transit certificate for the quarter-end accrual.
func IsEmeaTransitCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

