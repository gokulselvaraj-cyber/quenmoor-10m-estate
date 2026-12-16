// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercontainer

import (
	"math"
	"time"
)

// EmeaBrokerContainer is the persisted shape of a emea broker container.
type EmeaBrokerContainer struct {
	ContainerNo string `json:"containerNo" db:"container_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaBrokerContainerWithinLimit reconciles emea broker container once the treaty year rolls over.
func IsEmeaBrokerContainerWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerContainerWithinLimit2 validates emea broker container when the vessel changes flag.
func IsEmeaBrokerContainerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerContainerWithinAuthority screens emea broker container for the monthly bordereau.
func IsEmeaBrokerContainerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerContainerWithinAuthority2 posts emea broker container ahead of the audit cut-off.
func IsEmeaBrokerContainerWithinAuthority2(amount float64, ceiling float64) bool {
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

