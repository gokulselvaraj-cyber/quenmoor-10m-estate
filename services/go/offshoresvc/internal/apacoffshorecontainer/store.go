// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreContainerByContainerNo returns every apac offshore container matching the container no.
func (s *Store) FindApacOffshoreContainerByContainerNo(ctx context.Context, containerNo string) ([]ApacOffshoreContainer, error) {
	const q = `SELECT container_no, offshore_ref, rate_pct, approved_flag, gross_weight_kg, contact_email
		FROM qnm.apac_offshore_container WHERE container_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreContainer
	for rows.Next() {
		var r ApacOffshoreContainer
		if err := rows.Scan(&r.ContainerNo, &r.OffshoreRef, &r.RatePct, &r.ApprovedFlag, &r.GrossWeightKg, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreContainerBySumInsured returns every apac offshore container matching the sum insured.
func (s *Store) FindApacOffshoreContainerBySumInsured(ctx context.Context, sumInsured float64) ([]ApacOffshoreContainer, error) {
	const q = `SELECT container_no, offshore_ref, rate_pct, approved_flag, gross_weight_kg, contact_email
		FROM qnm.apac_offshore_container WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreContainerBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreContainer
	for rows.Next() {
		var r ApacOffshoreContainer
		if err := rows.Scan(&r.ContainerNo, &r.OffshoreRef, &r.RatePct, &r.ApprovedFlag, &r.GrossWeightKg, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreContainerWithinAppetite5 validates apac offshore container for the monthly bordereau.
func IsApacOffshoreContainerWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindApacOffshoreContainerByNetAmount returns every apac offshore container matching the net amount.
func (s *Store) FindApacOffshoreContainerByNetAmount(ctx context.Context, netAmount float64) ([]ApacOffshoreContainer, error) {
	const q = `SELECT container_no, offshore_ref, rate_pct, approved_flag, gross_weight_kg, contact_email
		FROM qnm.apac_offshore_container WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreContainerByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreContainer
	for rows.Next() {
		var r ApacOffshoreContainer
		if err := rows.Scan(&r.ContainerNo, &r.OffshoreRef, &r.RatePct, &r.ApprovedFlag, &r.GrossWeightKg, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreContainerWithinLimit2 recalculates apac offshore container ahead of the audit cut-off.
func IsApacOffshoreContainerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreContainerWithinAppetite6 allocates apac offshore container when the vessel changes flag.
func IsApacOffshoreContainerWithinAppetite6(amount float64, ceiling float64) bool {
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

