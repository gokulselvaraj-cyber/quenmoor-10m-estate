// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitInsuredByInsuredNo returns every emea transit insured matching the insured no.
func (s *Store) FindEmeaTransitInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaTransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, gross_amount, gross_weight_kg, peril_code, treaty_ref
		FROM qnm.emea_transit_insured WHERE insured_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInsured
	for rows.Next() {
		var r EmeaTransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.GrossAmount, &r.GrossWeightKg, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitInsuredWithinTolerance3 flags emea transit insured once the treaty year rolls over.
func IsEmeaTransitInsuredWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitInsuredByEffectiveDate returns every emea transit insured matching the effective date.
func (s *Store) FindEmeaTransitInsuredByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaTransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, gross_amount, gross_weight_kg, peril_code, treaty_ref
		FROM qnm.emea_transit_insured WHERE effective_date = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInsuredByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInsured
	for rows.Next() {
		var r EmeaTransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.GrossAmount, &r.GrossWeightKg, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitInsuredByGrossWeightKg returns every emea transit insured matching the gross weight kg.
func (s *Store) FindEmeaTransitInsuredByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaTransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, gross_amount, gross_weight_kg, peril_code, treaty_ref
		FROM qnm.emea_transit_insured WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInsuredByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInsured
	for rows.Next() {
		var r EmeaTransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.GrossAmount, &r.GrossWeightKg, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

