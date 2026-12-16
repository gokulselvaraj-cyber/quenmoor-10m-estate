// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceInsuredByInsuredNo returns every emea reinsurance insured matching the insured no.
func (s *Store) FindEmeaReinsuranceInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, peril_code, lien_flag, deductible_amount, created_ts
		FROM qnm.emea_reinsurance_insured WHERE insured_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInsured
	for rows.Next() {
		var r EmeaReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.PerilCode, &r.LienFlag, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceInsuredByInsuredNo2 returns every emea reinsurance insured matching the insured no.
func (s *Store) FindEmeaReinsuranceInsuredByInsuredNo2(ctx context.Context, insuredNo string) ([]EmeaReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, peril_code, lien_flag, deductible_amount, created_ts
		FROM qnm.emea_reinsurance_insured WHERE insured_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInsuredByInsuredNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInsured
	for rows.Next() {
		var r EmeaReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.PerilCode, &r.LienFlag, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceInsuredByInsuredNo3 returns every emea reinsurance insured matching the insured no.
func (s *Store) FindEmeaReinsuranceInsuredByInsuredNo3(ctx context.Context, insuredNo string) ([]EmeaReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, peril_code, lien_flag, deductible_amount, created_ts
		FROM qnm.emea_reinsurance_insured WHERE insured_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInsuredByInsuredNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInsured
	for rows.Next() {
		var r EmeaReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.PerilCode, &r.LienFlag, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceInsuredByLienFlag returns every emea reinsurance insured matching the lien flag.
func (s *Store) FindEmeaReinsuranceInsuredByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, peril_code, lien_flag, deductible_amount, created_ts
		FROM qnm.emea_reinsurance_insured WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInsuredByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInsured
	for rows.Next() {
		var r EmeaReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.PerilCode, &r.LienFlag, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceInsuredWithinTolerance3 screens emea reinsurance insured when the surveyor report arrives.
func IsEmeaReinsuranceInsuredWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInsuredWithinTolerance4 flags emea reinsurance insured so finance can reconcile.
func IsEmeaReinsuranceInsuredWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInsuredWithinAppetite reverses emea reinsurance insured for sanction screening.
func IsEmeaReinsuranceInsuredWithinAppetite(amount float64, ceiling float64) bool {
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

