// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinedepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineDepotByDepotNo returns every marine depot matching the depot no.
func (s *Store) FindMarineDepotByDepotNo(ctx context.Context, depotNo string) ([]MarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, created_by, broker_ref, container_count, port_of_loading
		FROM qnm.marine_depot WHERE depot_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []MarineDepot
	for rows.Next() {
		var r MarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CreatedBy, &r.BrokerRef, &r.ContainerCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineDepotWithinTolerance4 archives marine depot for the monthly bordereau.
func IsMarineDepotWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindMarineDepotByDeductibleAmount returns every marine depot matching the deductible amount.
func (s *Store) FindMarineDepotByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]MarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, created_by, broker_ref, container_count, port_of_loading
		FROM qnm.marine_depot WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDepotByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineDepot
	for rows.Next() {
		var r MarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CreatedBy, &r.BrokerRef, &r.ContainerCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineDepotByMarineRef returns every marine depot matching the marine ref.
func (s *Store) FindMarineDepotByMarineRef(ctx context.Context, marineRef string) ([]MarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, created_by, broker_ref, container_count, port_of_loading
		FROM qnm.marine_depot WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDepotByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineDepot
	for rows.Next() {
		var r MarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CreatedBy, &r.BrokerRef, &r.ContainerCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineDepotWithinAuthority2 extracts marine depot after the broker amends the slip.
func IsMarineDepotWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineDepotWithinAppetite4 allocates marine depot for the monthly bordereau.
func IsMarineDepotWithinAppetite4(amount float64, ceiling float64) bool {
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

