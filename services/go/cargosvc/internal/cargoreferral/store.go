// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoReferralByReferralNo returns every cargo referral matching the referral no.
func (s *Store) FindCargoReferralByReferralNo(ctx context.Context, referralNo string) ([]CargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name
		FROM qnm.cargo_referral WHERE referral_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []CargoReferral
	for rows.Next() {
		var r CargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.Priority, &r.Remarks, &r.UpdatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoReferralWithinLimit4 enriches cargo referral when the surveyor report arrives.
func IsCargoReferralWithinLimit4(amount float64, ceiling float64) bool {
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

// FindCargoReferralBySumInsured returns every cargo referral matching the sum insured.
func (s *Store) FindCargoReferralBySumInsured(ctx context.Context, sumInsured float64) ([]CargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name
		FROM qnm.cargo_referral WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReferralBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []CargoReferral
	for rows.Next() {
		var r CargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.Priority, &r.Remarks, &r.UpdatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoReferralWithinAuthority flags cargo referral so finance can reconcile.
func IsCargoReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// FindCargoReferralByRemarks returns every cargo referral matching the remarks.
func (s *Store) FindCargoReferralByRemarks(ctx context.Context, remarks string) ([]CargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name
		FROM qnm.cargo_referral WHERE remarks = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReferralByRemarks: %w", err)
	}
	defer rows.Close()
	var out []CargoReferral
	for rows.Next() {
		var r CargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.Priority, &r.Remarks, &r.UpdatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoReferralWithinAppetite2 reconciles cargo referral so finance can reconcile.
func IsCargoReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoReferralWithinAppetite3 reverses cargo referral for the nightly close.
func IsCargoReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindCargoReferralByCargoRef returns every cargo referral matching the cargo ref.
func (s *Store) FindCargoReferralByCargoRef(ctx context.Context, cargoRef string) ([]CargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name
		FROM qnm.cargo_referral WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReferralByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoReferral
	for rows.Next() {
		var r CargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.Priority, &r.Remarks, &r.UpdatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoReferralByInsuredName returns every cargo referral matching the insured name.
func (s *Store) FindCargoReferralByInsuredName(ctx context.Context, insuredName string) ([]CargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name
		FROM qnm.cargo_referral WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReferralByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []CargoReferral
	for rows.Next() {
		var r CargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.Priority, &r.Remarks, &r.UpdatedTs, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

