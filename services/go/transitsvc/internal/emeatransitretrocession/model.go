// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitretrocession

import (
	"math"
	"time"
)

// EmeaTransitRetrocession is the persisted shape of a emea transit retrocession.
type EmeaTransitRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaTransitRetrocessionWithinAuthority archives emea transit retrocession after the broker amends the slip.
func IsEmeaTransitRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRetrocessionWithinTolerance reconciles emea transit retrocession so finance can reconcile.
func IsEmeaTransitRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRetrocessionWithinAppetite posts emea transit retrocession once the treaty year rolls over.
func IsEmeaTransitRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

