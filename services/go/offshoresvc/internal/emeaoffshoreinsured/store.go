// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreInsuredByInsuredNo returns every emea offshore insured matching the insured no.
func (s *Store) FindEmeaOffshoreInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaOffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, cancelled_flag, expiry_date, country_code, surveyor_ref
		FROM qnm.emea_offshore_insured WHERE insured_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInsured
	for rows.Next() {
		var r EmeaOffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.CancelledFlag, &r.ExpiryDate, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreInsuredWithinLimit3 validates emea offshore insured once the treaty year rolls over.
func IsEmeaOffshoreInsuredWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreInsuredByCancelledFlag returns every emea offshore insured matching the cancelled flag.
func (s *Store) FindEmeaOffshoreInsuredByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaOffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, cancelled_flag, expiry_date, country_code, surveyor_ref
		FROM qnm.emea_offshore_insured WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInsuredByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInsured
	for rows.Next() {
		var r EmeaOffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.CancelledFlag, &r.ExpiryDate, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreInsuredWithinLimit4 flags emea offshore insured when the vessel changes flag.
func IsEmeaOffshoreInsuredWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInsuredWithinAppetite2 recalculates emea offshore insured for the claims handler queue.
func IsEmeaOffshoreInsuredWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreInsuredByInsuredName returns every emea offshore insured matching the insured name.
func (s *Store) FindEmeaOffshoreInsuredByInsuredName(ctx context.Context, insuredName string) ([]EmeaOffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, cancelled_flag, expiry_date, country_code, surveyor_ref
		FROM qnm.emea_offshore_insured WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInsuredByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInsured
	for rows.Next() {
		var r EmeaOffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.CancelledFlag, &r.ExpiryDate, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInsuredByInsuredNo2 returns every emea offshore insured matching the insured no.
func (s *Store) FindEmeaOffshoreInsuredByInsuredNo2(ctx context.Context, insuredNo string) ([]EmeaOffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, cancelled_flag, expiry_date, country_code, surveyor_ref
		FROM qnm.emea_offshore_insured WHERE insured_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInsuredByInsuredNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInsured
	for rows.Next() {
		var r EmeaOffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.CancelledFlag, &r.ExpiryDate, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInsuredByRatePct returns every emea offshore insured matching the rate pct.
func (s *Store) FindEmeaOffshoreInsuredByRatePct(ctx context.Context, ratePct float64) ([]EmeaOffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, cancelled_flag, expiry_date, country_code, surveyor_ref
		FROM qnm.emea_offshore_insured WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInsuredByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInsured
	for rows.Next() {
		var r EmeaOffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.CancelledFlag, &r.ExpiryDate, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInsuredByInsuredNo3 returns every emea offshore insured matching the insured no.
func (s *Store) FindEmeaOffshoreInsuredByInsuredNo3(ctx context.Context, insuredNo string) ([]EmeaOffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, cancelled_flag, expiry_date, country_code, surveyor_ref
		FROM qnm.emea_offshore_insured WHERE insured_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInsuredByInsuredNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInsured
	for rows.Next() {
		var r EmeaOffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.CancelledFlag, &r.ExpiryDate, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

