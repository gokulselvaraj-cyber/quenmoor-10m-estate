// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreInsuredByInsuredNo returns every offshore insured matching the insured no.
func (s *Store) FindOffshoreInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]OffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount
		FROM qnm.offshore_insured WHERE insured_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInsured
	for rows.Next() {
		var r OffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.SumInsured, &r.ContainerCount, &r.ContactEmail, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreInsuredByCountryCode returns every offshore insured matching the country code.
func (s *Store) FindOffshoreInsuredByCountryCode(ctx context.Context, countryCode string) ([]OffshoreInsured, error) {
	const q = `SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount
		FROM qnm.offshore_insured WHERE country_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInsuredByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInsured
	for rows.Next() {
		var r OffshoreInsured
		if err := rows.Scan(&r.InsuredNo, &r.OffshoreRef, &r.SumInsured, &r.ContainerCount, &r.ContactEmail, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreInsuredWithinAuthority2 posts offshore insured ahead of the audit cut-off.
func IsOffshoreInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

