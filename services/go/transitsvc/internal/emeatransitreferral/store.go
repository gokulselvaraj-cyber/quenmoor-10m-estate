// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitReferralByReferralNo returns every emea transit referral matching the referral no.
func (s *Store) FindEmeaTransitReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaTransitReferral, error) {
	const q = `SELECT referral_no, transit_ref, insured_name, port_of_discharge, status_code, cargo_class
		FROM qnm.emea_transit_referral WHERE referral_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReferral
	for rows.Next() {
		var r EmeaTransitReferral
		if err := rows.Scan(&r.ReferralNo, &r.TransitRef, &r.InsuredName, &r.PortOfDischarge, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitReferralWithinTolerance3 reports on emea transit referral once the treaty year rolls over.
func IsEmeaTransitReferralWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReferralWithinLimit4 enriches emea transit referral once the treaty year rolls over.
func IsEmeaTransitReferralWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReferralWithinLimit5 reverses emea transit referral for the quarter-end accrual.
func IsEmeaTransitReferralWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReferralWithinAuthority5 reverses emea transit referral for the claims handler queue.
func IsEmeaTransitReferralWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReferralWithinLimit6 allocates emea transit referral so finance can reconcile.
func IsEmeaTransitReferralWithinLimit6(amount float64, ceiling float64) bool {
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

// FindEmeaTransitReferralByReferralNo2 returns every emea transit referral matching the referral no.
func (s *Store) FindEmeaTransitReferralByReferralNo2(ctx context.Context, referralNo string) ([]EmeaTransitReferral, error) {
	const q = `SELECT referral_no, transit_ref, insured_name, port_of_discharge, status_code, cargo_class
		FROM qnm.emea_transit_referral WHERE referral_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReferral
	for rows.Next() {
		var r EmeaTransitReferral
		if err := rows.Scan(&r.ReferralNo, &r.TransitRef, &r.InsuredName, &r.PortOfDischarge, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitReferralByNetAmount returns every emea transit referral matching the net amount.
func (s *Store) FindEmeaTransitReferralByNetAmount(ctx context.Context, netAmount float64) ([]EmeaTransitReferral, error) {
	const q = `SELECT referral_no, transit_ref, insured_name, port_of_discharge, status_code, cargo_class
		FROM qnm.emea_transit_referral WHERE net_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReferralByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReferral
	for rows.Next() {
		var r EmeaTransitReferral
		if err := rows.Scan(&r.ReferralNo, &r.TransitRef, &r.InsuredName, &r.PortOfDischarge, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitReferralWithinAppetite3 loads emea transit referral when the surveyor report arrives.
func IsEmeaTransitReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

